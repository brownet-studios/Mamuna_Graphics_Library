#ifndef MAMUNA_ARRAY_H
#define MAMUNA_ARRAY_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct MA_Hashmap MA_Hashmap;
typedef struct MA_Hashmap_Int MA_Hashmap_Int;

typedef struct MA_Vector MA_Vector;

//This creates hashmap; example A scene must contain objects that you can reference by their IDs.
//countToIncrease by how much should it increase
MA_Hashmap* MA_CreateHashmap(size_t bytesPerElement, size_t countToIncrease);
//This destroys hashmap; returns a array of your objects and count; You have to handle their destruction
void* MA_DestroyHashmap(MA_Hashmap* hashmap, size_t* count);
//This returns array of your elements in hashmap and count
void* MA_HashmapGetAll(MA_Hashmap* hashmap, size_t* count);
//This adds your element to hashmap
void MA_HashmapAddElement(MA_Hashmap* hashmap, const char* id, const void* element);
//This removes your element with specified id from hashmap; You have to handle destroying it
void* MA_HashmapRemoveElement(MA_Hashmap* hashmap, const char* id);
//This returns your element with specified id
void* MA_HashmapGetElement(MA_Hashmap* hashmap, const char* id);
//This returns count of elements in hashmap
size_t MA_HashmapGetCount(MA_Hashmap* hashmap);

MA_Hashmap_Int* MA_CreateHashmapInt(size_t bytesPerElement, size_t countToIncrease);
void* MA_DestroyHashmapInt(MA_Hashmap_Int* hashmap, size_t* count);
void* MA_HashmapIntGetAll(MA_Hashmap_Int* hashmap, size_t* count);
void MA_HashmapIntAddElement(MA_Hashmap_Int* hashmap, size_t id, const void* element);
void* MA_HashmapIntRemoveElement(MA_Hashmap_Int* hashmap, size_t id);
void* MA_HashmapIntGetElement(MA_Hashmap_Int* hashmap, size_t id);
size_t MA_HashmapIntGetCount(MA_Hashmap_Int* hashmap);

//This creates vector; countToIncrease by how much should it increase
MA_Vector* MA_CreateVector(size_t bytesPerElement, size_t countToIncrease);
//This destroys vector; returns a array of your objects and count; You have to handle their destruction
void* MA_DestroyVector(MA_Vector* vector, size_t* count);
//This returns array of your elements in vector and count
void* MA_VectorGetAll(MA_Vector* vector, size_t* count);
//This adds your element to end of array
void MA_VectorPushBack(MA_Vector* vector, void* element);
//This removes and returns element from end of array
void* MA_VectorPopBack(MA_Vector* vector);
//This adds your element to start of array
void MA_VectorPushFront(MA_Vector* vector, void* element);
//This removes and returns element from start of array
void* MA_VectorPopFront(MA_Vector* vector);
//This return pointer to front of array
void* MA_VectorFront(MA_Vector* vector);
//This return pointer to back of array
void* MA_VectorBack(MA_Vector* vector);
//This returns count of elements in vector
size_t MA_VectorGetCount(MA_Vector* vector);

#endif
