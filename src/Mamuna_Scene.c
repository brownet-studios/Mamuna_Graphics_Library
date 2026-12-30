#include <Mamuna_Scene.h>
#include <Mamuna_Array.h>
#include <Mamuna_Threads.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef enum MS_TYPE {
	MS_START,
	MS_UPDATE,
	MS_END,
	MS_RENDER,
} MS_TYPE; 

typedef struct MS_Scene {
	MA_Hashmap* nodes;
} MS_Scene;

typedef struct MS_ARG {
	MS_Scene* scene;
	MS_RenderCallback render;
	Mamuna_Renderer* ren;
	void* extras;
	MS_TYPE type;
	size_t index;
	float delta;	
} MS_ARG;

MS_Scene* MS_CreateScene(){
	MS_Scene* scene = calloc(1, sizeof(MS_Scene));
	scene->nodes = MA_CreateHashmap(sizeof(MS_SceneNode), 50);
	return scene;
}

void MS_DestroyScene(MS_Scene* scene, bool mustEnd){
	if(!scene) return;

	if(scene->nodes){
		size_t count;
		MS_SceneNode* tmp = MA_DestroyHashmap(scene->nodes, &count);
		for(size_t i = 0; i < count; ++i){
			if(mustEnd && tmp[i].vtbl && tmp[i].vtbl->end)
				tmp[i].vtbl->end(&tmp[i]);
			if(tmp[i].name)
				free(tmp[i].name);
		}

		free(tmp);
	}

	free(scene);
}

void MS_SceneAddSceneNode(MS_Scene* scene, const char* parent, MS_SceneNode* node, bool start){
	if(!scene || !node) return;

	MS_SceneNode* tmpptr = MA_HashmapGetElement(scene->nodes, node->name);
	if(tmpptr && tmpptr->vtbl && tmpptr->vtbl->end)
		tmpptr->vtbl->end(tmpptr);
	if(parent){
		MS_SceneNode* p = MA_HashmapGetElement(scene->nodes, parent);
		if(p){
			if(!p->childrens){
				p->childrens = MA_CreateVector(sizeof(char*), 10);
			}
			MA_VectorPushBack(p->childrens, &node->name);
			node->parent = p;
		}
	}
	MA_HashmapAddElement(scene->nodes, node->name, node);
	MS_SceneNode* tmp = MA_HashmapGetElement(scene->nodes, node->name);
	tmp->scene = scene;
	tmp->name = strdup(node->name);
	if(start && tmp->vtbl && tmp->vtbl->start)
		tmp->vtbl->start(tmp);

}

void MS_SceneRemoveSceneNode(MS_Scene* scene, const char* name){
	if(!scene || !name) return;
	MS_SceneNode* tmp = MA_HashmapRemoveElement(scene->nodes, name);
	if(tmp){
		if(tmp->vtbl && tmp->vtbl->end)
			tmp->vtbl->end(tmp);
		if(tmp->childrens){
			size_t count;
			char** nodes = MA_DestroyVector(tmp->childrens, &count);
			if(nodes){
				for(size_t i = 0; i < count; ++i){
					MS_SceneRemoveSceneNode(scene, nodes[i]);
					free(nodes[i]);
				}
				free(nodes);
			}

		}
		if(tmp->name)
			free(tmp->name);

		free(tmp);
	}
}

void MS_SceneCreateSceneNode(MS_Scene* scene, const char* parent, const char* name, void* userData, void* renderData,
		MS_VTBL* vtbl,
		const vec3 position, const vec3 scale, const vec3 rotation, bool active,
		bool hide, bool mustStart){
	if(!scene || !name) return;

	MS_SceneNode tmp = {.scene = scene, .name = strdup(name),
		.userData = userData, .renderData = renderData,
		.vtbl = vtbl, .active = active, .hide = hide,
	};
	glm_vec3_copy(position, tmp.position);
	glm_vec3_copy(scale, tmp.scale);
	glm_vec3_copy(rotation, tmp.rotation);
	
	MS_SceneNode* tmpptr = MA_HashmapGetElement(scene->nodes, name);
	if(tmpptr && tmpptr->vtbl && tmpptr->vtbl->end)
		tmpptr->vtbl->end(tmpptr);
	if(parent){
		MS_SceneNode* p = MA_HashmapGetElement(scene->nodes, parent);
		if(p){
			if(!p->childrens){
				p->childrens = MA_CreateVector(sizeof(char*), 10);
			}
			MA_VectorPushBack(p->childrens, &tmp.name);
			tmp.parent = p;
		}
	}
	MA_HashmapAddElement(scene->nodes, name, &tmp);
	MS_SceneNode* tmpA = MA_HashmapGetElement(scene->nodes, name);
	tmpA->scene = scene;
	if(mustStart && tmpA->vtbl && tmpA->vtbl->start)
		tmpA->vtbl->start(tmpA);

}

MS_SceneNode* MS_SceneGetSceneNode(MS_Scene* scene, const char* name){
	if(!scene || !name) return NULL;

	return MA_HashmapGetElement(scene->nodes, name);
}

static void MS_WORK(void* arg){
	MS_ARG* ms = (MS_ARG*)arg;
	size_t count;
	MS_SceneNode* tmp = MA_HashmapGetAll(ms->scene->nodes, &count);
	//printf("%d\n", ms->type);
	if(ms->index >= count) return;
	switch(ms->type){
		case MS_START:
			if(tmp[ms->index].vtbl && tmp[ms->index].vtbl->start)
				tmp[ms->index].vtbl->start(&tmp[ms->index]);
			break;
		case MS_UPDATE:
			if(tmp[ms->index].active && tmp[ms->index].vtbl && tmp[ms->index].vtbl->update)
				tmp[ms->index].vtbl->update(&tmp[ms->index], ms->delta);
			break;
		case MS_END:
			if(tmp[ms->index].vtbl && tmp[ms->index].vtbl->end)
				tmp[ms->index].vtbl->end(&tmp[ms->index]);
			break;
		case MS_RENDER:
			if(!tmp[ms->index].hide && ms->render){
				ms->render(&tmp[ms->index], ms->ren, ms->extras);
			}
		default:
			break;
	}
}

void MS_SceneStart(MS_Scene* scene){
	if(!scene) return;
	size_t count;
	MS_SceneNode* tmp = MA_HashmapGetAll(scene->nodes, &count);
	if(!tmp || !count) return;

	if(!MT_IsInitied()){
		//printf("not\n");
		for(size_t i = 0; i < count; ++i){
			if(tmp[i].vtbl && tmp[i].vtbl->start)
				tmp[i].vtbl->start(&tmp[i]);
		}
		return;
	}
	size_t threads = (size_t)MT_GetThreadsCount();
	size_t countWorks = threads >= count ? count : threads;
	WORK works[countWorks];
	memset(works, 0, sizeof(WORK) * countWorks);
	size_t step = (count + threads - 1) / threads;

	MS_ARG args[count];
	memset(args, 0, sizeof(MS_ARG) * count);
	for(size_t i = 0, k = 0; i < countWorks && k < count; ++i){
		size_t remaining = count - k;
		size_t currentCount = remaining < step ? remaining : step;
		works[i].count = currentCount;
		works[i].bytesArg = sizeof(MS_ARG);
		works[i].work = calloc(1, sizeof(workFunction));
		works[i].work[0] = MS_WORK;
		works[i].oneFunction = true;
		works[i].arg = calloc(step, sizeof(workArg));
		for(size_t j = 0; j < step; ++j){
			//printf("%zu\n", j);
			size_t index = k + j;
			if(index >= count) break;
			args[index].index = index;
			args[index].type = MS_START;
			args[index].scene = scene;
			works[i].arg[j] = &args[index];
		}

		k += currentCount;
	}
	MT_AddWorks(countWorks, works);
	for(size_t i = 0; i < countWorks; ++i){

		if(works[i].arg)
			free(works[i].arg);
		if(works[i].work)
			free(works[i].work);
	}
}

void MS_SceneUpdate(MS_Scene* scene, float delta){
	if(!scene) return;
	size_t count;
	MS_SceneNode* tmp = MA_HashmapGetAll(scene->nodes, &count);
	if(!tmp || !count) return;

	if(!MT_IsInitied()){
		for(size_t i = 0; i < count; ++i){
			if(tmp[i].vtbl && tmp[i].vtbl->update)
				tmp[i].vtbl->update(&tmp[i], delta);
		}
		return;
	}
	size_t threads = (size_t)MT_GetThreadsCount();
	size_t countWorks = threads >= count ? count : threads;
	WORK works[countWorks];
	memset(works, 0, sizeof(WORK) * countWorks);

	size_t step = (count + threads - 1) / threads;
	
	size_t capacity = count * step;
	MS_ARG args[capacity];
	memset(args, 0, sizeof(MS_ARG) * capacity);
	for(size_t i = 0, k = 0; i < countWorks && k < count; ++i){
		size_t remaining = count - k;
		size_t currentCount = remaining < step ? remaining : step;
		works[i].count = currentCount;
		works[i].bytesArg = sizeof(MS_ARG);
		works[i].work = calloc(1, sizeof(workFunction));
		works[i].work[0] = MS_WORK;
		works[i].oneFunction = true;
		works[i].arg = calloc(step, sizeof(workArg));
		for(size_t j = 0; j < step; ++j){
			size_t index = k + j;
			args[index].index = index;
			args[index].type = MS_UPDATE;
			args[index].delta = delta;
			args[index].scene = scene;
			works[i].arg[j] = &args[index];
		}

		k += currentCount;
	}

	MT_AddWorks(countWorks, works);
	for(size_t i = 0; i < countWorks; ++i){
		if(works[i].arg)
			free(works[i].arg);
		if(works[i].work)
			free(works[i].work);
	}
}

void MS_SceneEnd(MS_Scene* scene){
	if(!scene) return;
	size_t count;
	MS_SceneNode* tmp = MA_HashmapGetAll(scene->nodes, &count);
	if(!tmp || !count) return;

	if(!MT_IsInitied()){
		for(size_t i = 0; i < count; ++i){
			if(tmp[i].vtbl && tmp[i].vtbl->end)
				tmp[i].vtbl->end(&tmp[i]);
		}
		return;
	}
	size_t threads = (size_t)MT_GetThreadsCount();
	size_t countWorks = threads >= count ? count : threads;
	WORK works[countWorks];
	memset(works, 0, sizeof(WORK) * countWorks);
	size_t step = (count + threads - 1) / threads;
	
	size_t capacity = count * step;
	MS_ARG args[capacity];
	memset(args, 0, sizeof(MS_ARG) * capacity);
	for(size_t i = 0, k = 0; i < countWorks && k < count; ++i){
		size_t remaining = count - k;
		size_t currentCount = remaining < step ? remaining : step;
		works[i].count = currentCount;
		works[i].bytesArg = sizeof(MS_ARG);
		works[i].work = calloc(1, sizeof(workFunction));
		works[i].work[0] = MS_WORK;
		works[i].oneFunction = true;
		works[i].arg = calloc(step, sizeof(workArg));
		for(size_t j = 0; j < step; ++j){
			size_t index = k + j;
			args[index].index = index;
			args[index].type = MS_END;
			args[index].scene = scene;
			works[i].arg[j] = &args[index];
		}

		k += currentCount;
	}

	MT_AddWorks(countWorks, works);
	for(size_t i = 0; i < countWorks; ++i){
		if(works[i].arg)
			free(works[i].arg);
		if(works[i].work)
			free(works[i].work);
	}
}

void MS_SceneRender(MS_Scene* scene, MS_RenderCallback callback, Mamuna_Renderer* ren, void* extras){
	if(!scene || !callback || !ren) return;
	size_t count;
	MS_SceneNode* tmp = MA_HashmapGetAll(scene->nodes, &count);
	if(!tmp || !count) return;

	if(!MT_IsInitied()){
		//printf("not\n");
		for(size_t i = 0; i < count; ++i){
				callback(&tmp[i], ren, extras);
		}
		return;
	}
	size_t threads = (size_t)MT_GetThreadsCount();
	size_t countWorks = threads >= count ? count : threads;
	WORK works[countWorks];
	memset(works, 0, sizeof(WORK) * countWorks);
	size_t step = (count + threads - 1) / threads;
	
	size_t capacity = count * step;
	MS_ARG args[capacity];
	memset(args, 0, sizeof(MS_ARG) * capacity);
	for(size_t i = 0, k = 0; i < countWorks && k < count; ++i){
		size_t remaining = count - k;
		size_t currentCount = remaining < step ? remaining : step;
		works[i].count = currentCount;
		works[i].bytesArg = sizeof(MS_ARG);
		works[i].work = calloc(1, sizeof(workFunction));
		works[i].work[0] = MS_WORK;
		works[i].oneFunction = true;
		works[i].arg = calloc(step, sizeof(workArg));
		for(size_t j = 0; j < step; ++j){
			size_t index = k + j;
			args[index].index = index;
			args[index].type = MS_RENDER;
			args[index].scene = scene;
			args[index].ren = ren;
			args[index].render = callback;
			args[index].extras = extras;
			works[i].arg[j] = &args[index];
		}

		k += currentCount;
	}

	MT_AddWorks(countWorks, works);
	for(size_t i = 0; i < countWorks; ++i){
		if(works[i].arg)
			free(works[i].arg);
		if(works[i].work)
			free(works[i].work);
	}
}

void MS_SceneNodeSetHide(MS_SceneNode* node, bool value){
	if(!node) return;
	
	node->hide = value;
	if(node->childrens){
		size_t count;
		char** tmpIndex = MA_VectorGetAll(node->childrens, &count);
		for(size_t i = 0; i < count; ++i){
			MS_SceneNode* tmp = MA_HashmapGetElement(node->scene->nodes, tmpIndex[i]);
			MS_SceneNodeSetHide(tmp, value);
		}
	}
}

void MS_SceneNodeSetActive(MS_SceneNode* node, bool value){
	if(!node) return;
	
	node->active = value;
	if(node->childrens){
		size_t count;
		char** tmpIndex = MA_VectorGetAll(node->childrens, &count);
		for(size_t i = 0; i < count; ++i){
			MS_SceneNode* tmp = MA_HashmapGetElement(node->scene->nodes, tmpIndex[i]);
			MS_SceneNodeSetActive(tmp, value);
		}
	}

}
