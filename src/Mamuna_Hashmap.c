#include <Mamuna_Array.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef enum MA_FLAG {
	EMPTY,
	DELETED,
	USED,
} MA_FLAG;

typedef struct MA_Node {
	MA_FLAG flag;
	char* id;
	void* ptr;
} MA_Node;

typedef struct MA_Node_Int {
	MA_FLAG flag;
	int id;
	void* ptr;
} MA_Node_Int;

typedef struct MA_Hashmap {
	MA_Node* nodes;
	void* data;
	size_t count;
	size_t capacity;
	size_t bytesPerElement;
	size_t countToIncrease;
} MA_Hashmap;

typedef struct MA_Hashmap_Int {
	MA_Node_Int* nodes;
	void* data;
	size_t count;
	size_t capacity;
	size_t bytesPerElement;
	size_t countToIncrease;
} MA_Hashmap_Int;

MA_Hashmap* MA_CreateHashmap(size_t bytesPerElement, size_t countToIncrease){
	MA_Hashmap* map = malloc(sizeof(MA_Hashmap));

	map->nodes = calloc(countToIncrease, sizeof(MA_Node));
	map->data = calloc(countToIncrease, bytesPerElement);

	map->count = 0;
	map->capacity = countToIncrease;
	map->bytesPerElement = bytesPerElement;
	map->countToIncrease = countToIncrease;

	return map;
}

void* MA_DestroyHashmap(MA_Hashmap* hashmap, size_t* count){
	if(!hashmap || !count) return NULL;

	*count = hashmap->count;

	for(size_t i = 0; i < hashmap->capacity; ++i){
		MA_Node* tmp = &hashmap->nodes[i];
		if(tmp->flag != USED) continue;
		free(tmp->id);

	}

	free(hashmap->nodes);
	void* data = hashmap->data;
	free(hashmap);

	return data;
}

void* MA_HashmapGetAll(MA_Hashmap* hashmap, size_t* count){
	if(!hashmap || !count) return NULL;
	*count = hashmap->count;
	return hashmap->data;
}

size_t hash(const char* id){
	size_t h = 1241231241233;

	char c;
	while((c = *(id++)) != '\0' && c != EOF){
		h = h * 33 + c;
	}

	return h;
}

void MA_HashmapRealloc(MA_Hashmap* hashmap, size_t nc){
	hashmap->data = realloc(hashmap->data, hashmap->bytesPerElement * nc);
	MA_Node* tmpNodes = calloc(nc, sizeof(MA_Node));

	for(size_t i = 0; i < hashmap->capacity; ++i){
		MA_Node* tmpA = &hashmap->nodes[i];
		if(tmpA->flag != USED) continue;

		size_t index = hash(tmpA->id) % nc;
		MA_Node* tmpB = &tmpNodes[index];
		while(tmpB->flag != EMPTY){
			index = ++index % nc;
			tmpB = &tmpNodes[index];
		}

		tmpB->id = tmpA->id;
		tmpB->ptr = tmpA->ptr;
		tmpB->flag = tmpA->flag;
	}

	free(hashmap->nodes);
	hashmap->nodes = tmpNodes;
	hashmap->capacity = nc;
}

void MA_HashmapAddElement(MA_Hashmap* hashmap, const char* id, void* element){
	if(!id || !hashmap || !element) return;

	if(hashmap->count + 1 >= hashmap->capacity){
		MA_HashmapRealloc(hashmap, hashmap->capacity + hashmap->countToIncrease);
	}
	if(hashmap->capacity > hashmap->countToIncrease * 2 && hashmap->count <= (hashmap->capacity - hashmap->countToIncrease * 2)){
		MA_HashmapRealloc(hashmap, hashmap->capacity - hashmap->countToIncrease);
	}

	size_t index = hash(id) % hashmap->capacity;
	size_t start = index;
	
	MA_Node* tmp = &hashmap->nodes[index];
	MA_Node* fd = NULL;
	while(tmp->flag != EMPTY){
		if(tmp->flag == DELETED && !fd){
			fd = tmp;
		}

		if(tmp->flag == USED && strcmp(tmp->id, id) == 0){
			memcpy(tmp->ptr, element, hashmap->bytesPerElement);
			return;
		}

		index = ++index % hashmap->capacity;
		if(index == start){
			if(fd) break;
			return;
		}

		tmp = &hashmap->nodes[index];
	}

	if(fd) tmp = fd;

	tmp->flag = USED;
	tmp->ptr = hashmap->data + (hashmap->count++ * hashmap->bytesPerElement);
	tmp->id = strdup(id);
	memcpy(tmp->ptr, element, hashmap->bytesPerElement);
}

MA_Node* MA_HashmapGetNode(MA_Hashmap* hashmap, const char* id){
	if(!hashmap || !id) return NULL;

	size_t index = hash(id) % hashmap->capacity;
	size_t start = index;
	
	MA_Node* tmp = &hashmap->nodes[index];
	while(tmp->flag != EMPTY){
		if(tmp->flag == USED && strcmp(tmp->id, id) == 0){
			return tmp;
		}

		index = ++index % hashmap->capacity;
		if(start == index){
			break;
		}

		tmp = &hashmap->nodes[index];
	}

	return NULL;
}

void* MA_HashmapRemoveElement(MA_Hashmap* hashmap, const char* id){
	MA_Node* tmp = MA_HashmapGetNode(hashmap, id);
	if(!tmp) return NULL;

	void* data = malloc(hashmap->bytesPerElement);
	memcpy(data, tmp->ptr, hashmap->bytesPerElement);
	
	size_t i;
	for(i = 0; i < hashmap->count; ++i){
		if((hashmap->data + i * hashmap->bytesPerElement) == tmp->ptr){
			break;
		}
	}

	size_t delta = hashmap->count - 1 - i;
	
	for(i = 0; i < hashmap->capacity; ++i){
		MA_Node* tmpNode = &hashmap->nodes[i];
		if(tmpNode->ptr == (tmp->ptr + delta * hashmap->bytesPerElement)){
			tmpNode->ptr = tmp->ptr;
		}
	}

	memcpy(tmp->ptr, tmp->ptr + delta * hashmap->bytesPerElement, hashmap->bytesPerElement);
	memset(tmp->ptr + delta * hashmap->bytesPerElement, 0, hashmap->bytesPerElement);


	--hashmap->count;

	if(hashmap->capacity > hashmap->countToIncrease * 2 && hashmap->count <= (hashmap->capacity - hashmap->countToIncrease * 2)){
		MA_HashmapRealloc(hashmap, hashmap->capacity - hashmap->countToIncrease);
	}
	
	tmp->flag = DELETED;
	free(tmp->id);

	return data;
}

void* MA_HashmapGetElement(MA_Hashmap* hashmap, const char* id){
	MA_Node* tmp = MA_HashmapGetNode(hashmap, id);
	if(!tmp) return NULL;

	return tmp->ptr;
}

size_t MA_HashmapGetCount(MA_Hashmap* hashmap){
	if(!hashmap) return 0;
	return hashmap->count;
}

MA_Hashmap_Int* MA_CreateHashmapInt(size_t bytesPerElement, size_t countToIncrease){
	MA_Hashmap_Int* map = malloc(sizeof(MA_Hashmap_Int));

	map->nodes = calloc(countToIncrease, sizeof(MA_Node_Int));
	map->data = calloc(countToIncrease, bytesPerElement);

	map->count = 0;
	map->capacity = countToIncrease;
	map->bytesPerElement = bytesPerElement;
	map->countToIncrease = countToIncrease;

	return map;
}

void* MA_DestroyHashmapInt(MA_Hashmap_Int* hashmap, size_t* count){
	if(!hashmap || !count) return NULL;

	*count = hashmap->count;

	free(hashmap->nodes);
	void* data = hashmap->data;
	free(hashmap);

	return data;
}

void* MA_HashmapIntGetAll(MA_Hashmap_Int* hashmap, size_t* count){
	if(!hashmap || !count) return NULL;
	*count = hashmap->count;
	return hashmap->data;
}

size_t hashInt(size_t i){
	size_t h = 67734123212312UL;
	i <<= 7;
	i ^= h;


	return i;
}

void MA_HashmapIntRealloc(MA_Hashmap_Int* hashmap, size_t nc){
	hashmap->data = realloc(hashmap->data, hashmap->bytesPerElement * nc);
	MA_Node_Int* tmpNodes = calloc(nc, sizeof(MA_Node_Int));

	for(size_t i = 0; i < hashmap->capacity; ++i){
		MA_Node_Int* tmpA = &hashmap->nodes[i];
		if(tmpA->flag != USED) continue;

		size_t index = hashInt(tmpA->id) % nc;
		MA_Node_Int* tmpB = &tmpNodes[index];
		while(tmpB->flag != EMPTY){
			index = ++index % nc;
			tmpB = &tmpNodes[index];
		}

		tmpB->id = tmpA->id;
		tmpB->ptr = tmpA->ptr;
		tmpB->flag = tmpA->flag;
	}

	free(hashmap->nodes);
	hashmap->nodes = tmpNodes;
	hashmap->capacity = nc;
}

void MA_HashmapIntAddElement(MA_Hashmap_Int* hashmap, size_t id, void* element){
	if(!hashmap || !element) return;

	if(hashmap->count + 1 >= hashmap->capacity){
		MA_HashmapIntRealloc(hashmap, hashmap->capacity + hashmap->countToIncrease);
	}
	if(hashmap->capacity > hashmap->countToIncrease * 2 && hashmap->count <= (hashmap->capacity - hashmap->countToIncrease * 2)){
		MA_HashmapIntRealloc(hashmap, hashmap->capacity - hashmap->countToIncrease);
	}

	size_t index = hashInt(id) % hashmap->capacity;
	size_t start = index;
	
	MA_Node_Int* tmp = &hashmap->nodes[index];
	MA_Node_Int* fd = NULL;
	while(tmp->flag != EMPTY){
		if(tmp->flag == DELETED && !fd){
			fd = tmp;
		}

		if(tmp->flag == USED && tmp->id == id){
			memcpy(tmp->ptr, element, hashmap->bytesPerElement);
			return;
		}

		index = ++index % hashmap->capacity;
		if(index == start){
			if(fd) break;
			return;
		}

		tmp = &hashmap->nodes[index];
	}

	if(fd) tmp = fd;

	tmp->flag = USED;
	tmp->ptr = hashmap->data + (hashmap->count++ * hashmap->bytesPerElement);
	tmp->id = id;
	memcpy(tmp->ptr, element, hashmap->bytesPerElement);
}

MA_Node_Int* MA_HashmapIntGetNode(MA_Hashmap_Int* hashmap, size_t id){
	if(!hashmap) return NULL;

	size_t index = hashInt(id) % hashmap->capacity;
	size_t start = index;
	
	MA_Node_Int* tmp = &hashmap->nodes[index];
	while(tmp->flag != EMPTY){
		if(tmp->flag == USED && tmp->id == id){
			return tmp;
		}

		index = ++index % hashmap->capacity;
		if(start == index){
			break;
		}

		tmp = &hashmap->nodes[index];
	}

	return NULL;
}

void* MA_HashmapIntRemoveElement(MA_Hashmap_Int* hashmap, size_t id){
	MA_Node_Int* tmp = MA_HashmapIntGetNode(hashmap, id);
	if(!tmp) return NULL;

	void* data = malloc(hashmap->bytesPerElement);
	memcpy(data, tmp->ptr, hashmap->bytesPerElement);
	
	size_t i;
	for(i = 0; i < hashmap->count; ++i){
		if((hashmap->data + i * hashmap->bytesPerElement) == tmp->ptr){
			break;
		}
	}

	size_t delta = hashmap->count - 1 - i;
	
	for(i = 0; i < hashmap->capacity; ++i){
		MA_Node_Int* tmpNode = &hashmap->nodes[i];
		if(tmpNode->ptr == (tmp->ptr + delta * hashmap->bytesPerElement)){
			tmpNode->ptr = tmp->ptr;
		}
	}

	memcpy(tmp->ptr, tmp->ptr + delta * hashmap->bytesPerElement, hashmap->bytesPerElement);
	memset(tmp->ptr + delta * hashmap->bytesPerElement, 0, hashmap->bytesPerElement);


	--hashmap->count;

	if(hashmap->capacity > hashmap->countToIncrease * 2 && hashmap->count <= (hashmap->capacity - hashmap->countToIncrease * 2)){
		MA_HashmapIntRealloc(hashmap, hashmap->capacity - hashmap->countToIncrease);
	}
	
	tmp->flag = DELETED;

	return data;
}

void* MA_HashmapIntGetElement(MA_Hashmap_Int* hashmap, size_t id){
	MA_Node_Int* tmp = MA_HashmapIntGetNode(hashmap, id);
	if(!tmp) return NULL;

	return tmp->ptr;
}

size_t MA_HashmapIntGetCount(MA_Hashmap_Int* hashmap){
	if(!hashmap) return 0;
	return hashmap->count;
}
