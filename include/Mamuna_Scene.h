#ifndef MAMUNA_SCENE_H
#define MAMUNA_SCENE_H

#include <Mamuna_Math.h>

typedef struct MS_SceneNode MS_SceneNode;

typedef void (*MS_SNFunction)(MS_SceneNode* node);
typedef void (*MS_SNUpdateFunction)(MS_SceneNode* node, float delta);

typedef struct MS_Scene MS_Scene;

typedef struct MS_SceneNode {
	MS_Scene* scene;
	char* name;
	void* userData;
	void* renderData;
	MS_SNFunction start;
	MS_SNUpdateFunction update;
	MS_SNFunction end;
	vec3 position;
	vec3 scale;
	vec3 rotation;
} MS_SceneNode;



MS_Scene* MS_CreateScene(); 
void MS_DestroyScene(MS_Scene* scene, bool mustEnd);

void MS_SceneAddSceneNode(MS_Scene* scene, MS_SceneNode* node, bool start);
void MS_SceneRemoveSceneNode(MS_Scene* scene, const char* name);
void MS_SceneCreateSceneNode(MS_Scene* scene, const char* name, void* userData, void* renderData,
		MS_SNFunction start, MS_SNFunction end, MS_SNUpdateFunction update,
		const vec3 position, const vec3 scale, const vec3 rotation, bool mustStart);

void MS_SceneStart(MS_Scene* scene);
void MS_SceneUpdate(MS_Scene* scene, float delta);
void MS_SceneEnd(MS_Scene* scene);

const MS_SceneNode* MS_SceneGetNodes(MS_Scene* scene, size_t* count);
MS_SceneNode* MS_SceneGetNode(MS_Scene* scene, const char* id);


#endif
