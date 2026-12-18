#include <Mamuna_Array.h>
#include <string.h>
#include <stdlib.h>

typedef struct MA_Vector {
	size_t capacity;
	size_t count;
	size_t countToIncrease;
	size_t bytesPerElement;
	void* data;
} MA_Vector;

MA_Vector* MA_CreateVector(size_t bytesPerElement, size_t countToIncrease){
	MA_Vector* vector = malloc(sizeof(MA_Vector));

	vector->data = calloc(countToIncrease, bytesPerElement);
	vector->capacity = countToIncrease;
	vector->count = 0;
	vector->countToIncrease = countToIncrease;
	vector->bytesPerElement = bytesPerElement;

	return vector;
}

void* MA_DestroyVector(MA_Vector* vector, size_t* count){
	if(!vector || !count) return NULL;
	*count = vector->count;
	void* tmp = vector->data;
	free(vector);
	return tmp;
}

void* MA_VectorGetAll(MA_Vector* vector, size_t* count){
	if(!vector || !count) return NULL;
	*count = vector->count;
	return vector->data;
}

void MA_VectorRealloc(MA_Vector* vector, size_t nc){
	if(!vector) return;

	void* tmp = calloc(nc, vector->bytesPerElement);
	for(size_t i = 0; i < vector->count; ++i){
		memcpy(tmp + (i * vector->bytesPerElement),
				vector->data + (i * vector->bytesPerElement),
				vector->bytesPerElement);
	}

	free(vector->data);
	vector->data = tmp;
	vector->capacity = nc;
}

void MA_VectorPushBack(MA_Vector* vector, void* element){
	if(!vector || !element) return;
	if(vector->count + 1 >= vector->capacity){
		MA_VectorRealloc(vector, vector->capacity + vector->countToIncrease);
	}
	if(vector->capacity > vector->countToIncrease * 2 && vector->count <= (vector->capacity - vector->countToIncrease * 2)){
		MA_VectorRealloc(vector, vector->capacity - vector->countToIncrease);
	}

	memcpy(vector->data + (vector->count++ * vector->bytesPerElement),
			element, vector->bytesPerElement);
}

void* MA_VectorPopBack(MA_Vector* vector){
	if(!vector || vector->count == 0) return NULL;



	void* tmp = malloc(vector->bytesPerElement);
	memcpy(tmp,
			vector->data + (--vector->count * vector->bytesPerElement),
			vector->bytesPerElement);

	if(vector->capacity > vector->countToIncrease * 2 && vector->count <= (vector->capacity - vector->countToIncrease * 2)){
		MA_VectorRealloc(vector, vector->capacity - vector->countToIncrease);
	}

	return tmp;
}

void MA_VectorPushFront(MA_Vector* vector, void* element){
	if(!vector || !element) return;

	if(vector->count + 1 >= vector->capacity){
		MA_VectorRealloc(vector, vector->capacity + vector->countToIncrease);
	}
	if(vector->capacity > vector->countToIncrease * 2 && vector->count <= (vector->capacity - vector->countToIncrease * 2)){
		MA_VectorRealloc(vector, vector->capacity - vector->countToIncrease);
	}
	
	for(size_t i = vector->count; i > 0; --i){
		memcpy(vector->data + (i * vector->bytesPerElement),
				vector->data + ((i - 1) * vector->bytesPerElement),
				vector->bytesPerElement);
	}

	memcpy(vector->data, element, vector->bytesPerElement);

	++vector->count;
}

void* MA_VectorPopFront(MA_Vector* vector){
	if(!vector || vector->count == 0) return NULL;

	void* tmp = malloc(vector->bytesPerElement);
	memcpy(tmp, vector->data, vector->bytesPerElement);
	for(size_t i = 1; i < vector->count; ++i){
		memcpy(vector->data + ((i - 1) * vector->bytesPerElement),
				vector->data + (i * vector->bytesPerElement),
				vector->bytesPerElement);
	}
	--vector->count;

	if(vector->capacity > vector->countToIncrease * 2 && vector->count <= (vector->capacity - vector->countToIncrease * 2)){
		MA_VectorRealloc(vector, vector->capacity - vector->countToIncrease);
	}

	return tmp;
}

void* MA_VectorFront(MA_Vector* vector){
	return vector->data;
}

void* MA_VectorBack(MA_Vector* vector){
	return vector->data + ((vector->count - 1) * vector->bytesPerElement);
}

size_t MA_VectorGetCount(MA_Vector* vector){
	if(!vector) return 0;
	return vector->count;
}
