#ifndef MAMUNA_SCENE_H
#define MAMUNA_SCENE_H

#include <Mamuna.h>
#include <Mamuna_Array.h>
#include <Mamuna_Math.h>

typedef struct MS_SceneNode MS_SceneNode;

typedef void (*MS_SNFunction)(MS_SceneNode* node);
typedef void (*MS_SNUpdateFunction)(MS_SceneNode* node, float delta);
typedef void (*MS_RenderCallback)(MS_SceneNode* node, Mamuna_Renderer*, void* extras);

typedef struct MS_Scene MS_Scene;
typedef struct MS_Names MS_Names;

typedef struct MS_VTBL {
	MS_SNFunction start;
	MS_SNUpdateFunction update;
	MS_SNFunction end;
} MS_VTBL;

typedef struct MS_SceneNode {
	MS_Scene* scene;
	MS_SceneNode* parent;
	MA_Vector* childrens; //names
	char* name;
	void* userData;
	void* renderData;
	MS_VTBL* vtbl;
	vec3 position;
	vec3 scale;
	vec3 rotation;
	bool active;
	bool hide;
} MS_SceneNode;



MS_Scene* MS_CreateScene(); 
void MS_DestroyScene(MS_Scene* scene, bool mustEnd);

void MS_SceneAddSceneNode(MS_Scene* scene, const char* parent, MS_SceneNode* node, bool start);
void MS_SceneRemoveSceneNode(MS_Scene* scene, const char* name);
void MS_SceneCreateSceneNode(MS_Scene* scene, const char* parent, const char* name, void* userData, void* renderData,
		MS_VTBL* vtbl,
		const vec3 position, const vec3 scale, const vec3 rotation, bool active,
		bool hide, bool mustStart);
MS_SceneNode* MS_SceneGetSceneNode(MS_Scene* scene, const char* name);

void MS_SceneStart(MS_Scene* scene);
void MS_SceneUpdate(MS_Scene* scene, float delta);
void MS_SceneEnd(MS_Scene* scene);
void MS_SceneRender(MS_Scene* scene, MS_RenderCallback, Mamuna_Renderer*, void* extras);

const MS_SceneNode* MS_SceneGetNodes(MS_Scene* scene, size_t* count);
MS_SceneNode* MS_SceneGetNode(MS_Scene* scene, const char* id);

void MS_SceneNodeSetHide(MS_SceneNode* node, bool);
void MS_SceneNodeSetActive(MS_SceneNode* node, bool);

#endif
