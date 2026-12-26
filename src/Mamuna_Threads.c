#include <Mamuna_Threads.h>
#include <Mamuna_Array.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>

typedef struct WORKPriv {
	WORK pub;
	void* buff;
} WORKPriv;

typedef struct MT_Mutex {
	mtx_t mutex;
} MT_Mutex;


static atomic_bool waitLoop;
static bool init = false;
static uint8_t countThreads = 0;
static uint8_t* threadsID = NULL;
static atomic_uint_fast8_t acceptedWorks = 0;
static thrd_t* threads = NULL;
static mtx_t mutex;

static MA_Vector* vectorWorks = NULL;
static WORKPriv* accepted = NULL;

static int wait_loop(void* arg){
	while(atomic_load(&waitLoop)){
		uint8_t id = *((uint8_t*)arg);
		if(!accepted){
			break;
		}
		//printf("accepted %u\n", atomic_load(&acceptedWorks));
		//printf("%zu %zu\n", id, accepted[id].pub.count); 
		if(accepted[id].pub.count){

			if(accepted[id].pub.oneFunction){
				
				//printf("%u\n", id);
				//printf("one\n");
				for(size_t i = 0; i < accepted[id].pub.count && atomic_load(&waitLoop); ++i){
					//printf("%zu %zu\n", id, i);
					accepted[id].pub.work[0](accepted[id].pub.arg ? (accepted[id].pub.oneArg ?
								accepted[id].pub.arg[0] :
								accepted[id].pub.arg[i]) : NULL);
				}
			} else {

				
				//printf("%zu\n", accepted[id].count);
				for(size_t i = 0; i < accepted[id].pub.count && atomic_load(&waitLoop); ++i){
					//printf("%zu %zu\n", id, i);
					accepted[id].pub.work[i](accepted[id].pub.arg ? (accepted[id].pub.oneArg ?
								accepted[id].pub.arg[0] :
								accepted[id].pub.arg[i]) : NULL);
				}
			}

			if(accepted[id].pub.work){
				free(accepted[id].pub.work);
				accepted[id].pub.work = NULL;
	
			}
			if(accepted[id].pub.arg){
				if(accepted[id].pub.oneArg){	
					if(accepted[id].pub.arg[0]){
						free(accepted[id].pub.arg[0]);
					}
				} else {
					if(accepted[id].buff)
						free(accepted[id].buff);
					accepted[id].buff = NULL;
				}
				
				free(accepted[id].pub.arg);	
				accepted[id].pub.arg = NULL;
			}
			atomic_fetch_sub(&acceptedWorks, 1);
			accepted[id].pub.count = 0;
			//printf("complete %zu %u\n", id, atomic_load(&acceptedWorks));

			//printf("post complete %zu %u\n", id, atomic_load(&acceptedWorks));
		}


		if(!accepted[id].pub.count){
			mtx_lock(&mutex);
			//printf("pre %zu\n", MA_VectorGetCount(vectorWorks));
			WORKPriv* tmp = MA_VectorPopFront(vectorWorks);
			//printf("post %zu\n", MA_VectorGetCount(vectorWorks));
			if(tmp){
				atomic_fetch_add(&acceptedWorks, 1);
				memcpy(accepted + id, tmp, sizeof(WORKPriv));
				//printf("%zu %zu\n", id, accepted[id].pub.count);
				free(tmp);

			}
			mtx_unlock(&mutex);
		}

		//printf("%u\n", *((uint8_t*)arg));
		bool isEmpty = false; 		
		do {
			//printf("%zu\n", MA_VectorGetCount(vectorWorks));
			thrd_yield();
			mtx_lock(&mutex);
			isEmpty = !MA_VectorGetCount(vectorWorks);
			mtx_unlock(&mutex);
		} while(isEmpty && atomic_load(&waitLoop) && !accepted[id].pub.count);
	}

	thrd_exit(0);
	return 0;
}


bool MT_Init(uint8_t Threads){
	if(!Threads){
		printf("WARNING: THREADS CANNOT BE 0, RETURNING\n");
		return false;
	}
	
	vectorWorks = MA_CreateVector(sizeof(WORKPriv), Threads * 5);
	if(!vectorWorks){
		printf("ERROR THREADS: INIT: 0x21\n");
		return false;
	}
	accepted = calloc(Threads, sizeof(WORKPriv));
	if(!accepted){
		size_t count;
		free(MA_DestroyVector(vectorWorks, &count));
		printf("ERROR THREADS: INIT: 0x22\n");
		return false;
	}

	mtx_init(&mutex, mtx_plain | mtx_recursive);
	atomic_store(&waitLoop, true);
	countThreads = Threads;
	threads = calloc(Threads, sizeof(thrd_t));
	if(!threads){
		free(accepted);
		size_t count;
		free(MA_DestroyVector(vectorWorks, &count));
		printf("ERROR THREADS: INIT: 0x2\n");
		return false;
	}

	threadsID = calloc(Threads, sizeof(uint8_t));
	if(!threadsID){
		free(accepted);
		size_t count;
		free(MA_DestroyVector(vectorWorks, &count));

		free(threads);
		threads = NULL;
		printf("ERROR THREADS: INIT: 0x3\n");
		return false;
	}
	bool isGood = true;
	uint8_t i;
	for(i = 0; i < Threads; ++i){
		threadsID[i] = i;
		int val = thrd_create(&threads[i], wait_loop, (void*)&threadsID[i]);
		if(val != thrd_success){
			printf("%s\n", val == thrd_nomem ? "ERROR THREADS: INIT: NO MEM ENOUGH: 0x4" :
					"ERROR THREADS: INIT: 0x5");
			isGood = false;
			break;
		}
	}

	if(!isGood){
		waitLoop = false;
		for(uint8_t j = 0; j < i; ++j){
			thrd_join(threads[j], NULL);
		}
		free(accepted);
		size_t count;
		free(MA_DestroyVector(vectorWorks, &count));

		free(threads);
		threads = NULL;
		waitLoop = true;
		return false;
	}

	init = true;
	return true;

}

void MT_Quit(){
	if(threads || countThreads){
		atomic_store(&waitLoop, false);
		for(size_t i = 0; i < countThreads; ++i){
			thrd_join(threads[i], NULL);
		}
		free(threads);
		threads = NULL;
	}
	if(threadsID) free(threadsID);
	
	if(vectorWorks){
		size_t count;
		WORKPriv* tmp = MA_DestroyVector(vectorWorks, &count);
		for(size_t i = 0; i < count; ++i){
			if(tmp[i].pub.work)
				free(tmp[i].pub.work);
			if(tmp[i].buff)
				free(tmp[i].buff);
			if(tmp[i].pub.arg)
				free(tmp[i].pub.arg);
		}
		free(tmp);
	}

	if(accepted){
		free(accepted);
	}
	mtx_destroy(&mutex);

}

void MT_AddWorks(size_t count, WORK* works){
	if(!init || !count || !works || !works[0].work) return;
	WORKPriv* tmp = calloc(count, sizeof(WORKPriv));
	for(size_t i = 0; i < count; ++i){
		if(!works[i].count) continue;
		memcpy(&tmp[i].pub, works + i, sizeof(WORK));
		tmp[i].pub.work = calloc(works[i].oneFunction ? 1 : works[i].count, sizeof(workFunction));
		memcpy(tmp[i].pub.work, works[i].work, sizeof(workFunction) * 
				(works[i].oneFunction ? 1 : works[i].count));
		if(works[i].arg){
			if(tmp[i].pub.oneArg){
				tmp[i].pub.arg = calloc(1, sizeof(workArg));
				tmp[i].pub.arg[0] = malloc(works[i].bytesArg);
				memcpy(tmp[i].pub.arg[0], works[i].arg[0], works[i].bytesArg);
			} else {
				tmp[i].pub.arg = calloc(works[i].count, sizeof(workArg));
				tmp[i].buff = malloc(works[i].bytesArg * works[i].count);
				for(size_t j = 0; j < works[i].count; ++j){
					tmp[i].pub.arg[j] = tmp[i].buff + (j * works[i].bytesArg);
					memcpy(tmp[i].pub.arg[j], works[i].arg[j], works[i].bytesArg);
				}
				//printf("add\n");
			}
		}
		mtx_lock(&mutex);
		MA_VectorPushBack(vectorWorks, &tmp[i]);
		mtx_unlock(&mutex);
	}

	free(tmp);

}

bool MT_IsInitied(){
	return init;
}

uint8_t MT_GetThreadsCount(){
	return countThreads;
}

size_t MT_GetCountWorks(){
	if(!vectorWorks) return 0;
	return MA_VectorGetCount(vectorWorks);
}

uint8_t MT_GetCountWorking(){
	return atomic_load(&acceptedWorks);
}

void MT_Sync(){
	do {
		thrd_yield();
	} while(MA_VectorGetCount(vectorWorks) || atomic_load(&acceptedWorks));
}

MT_Mutex* MT_CreateMutex(){
	if(!init) return NULL;
	MT_Mutex* mutex = calloc(1, sizeof(MT_Mutex));
	mtx_init(&mutex->mutex, 0);
	return mutex;
}

void MT_DestroyMutex(MT_Mutex* mutex){
	if(!init || !mutex) return;
	mtx_destroy(&mutex->mutex);
	free(mutex);
}

void MT_MutexLock(MT_Mutex* mutex){
	if(!init || !mutex) return;
	mtx_lock(&mutex->mutex);
}

void MT_MutexUnlock(MT_Mutex* mutex){
	if(!init || !mutex) return;
	mtx_unlock(&mutex->mutex);
}
