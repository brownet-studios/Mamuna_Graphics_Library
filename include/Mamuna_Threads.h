#ifndef MAMUNA_THREADS_H
#define MAMUNA_THREADS_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

typedef void (*workFunction)(void*);
typedef void* workArg;

typedef struct WORK {
	size_t count;
	size_t bytesArg;
	workFunction* work;
	workArg* arg;
	bool oneFunction;
	bool oneArg;
} WORK;

bool MT_Init(uint8_t threads);
void MT_Quit();

bool MT_IsInitied();
uint8_t MT_GetThreadsCount();
size_t MT_GetCountWorks();
uint8_t MT_GetCountWorking();

void MT_Sync();

void MT_AddWorks(size_t count, WORK* works);


#endif
