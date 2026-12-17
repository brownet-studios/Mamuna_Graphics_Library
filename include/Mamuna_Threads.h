#ifndef MAMUNA_THREADS_H
#define MAMUNA_THREADS_H

typedef void (*workFunction)(void*);

typedef struct WORK {
	size_t count;
	size_t bytesArg;
	workFunction* work;
	void* arg;
} WORK;

bool MT_Init(uint8_t threads);
void MT_Quit();

void MT_AddWorks(size_t count, WORK* works);

#endif
