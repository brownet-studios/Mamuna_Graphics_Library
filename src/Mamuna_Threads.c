#include <Mamuna_Threads.h>
#include <Mamuna_Array.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>

static bool waitLoop = true;
static bool init = false;
static uint8_t countThreads = 0;
static uint8_t* threadsID = NULL;
static thrd_t* threads = NULL;
static mtx_t mutex;

static MA_Vector* vectorWorks = NULL;
static WORK* accepted = NULL;

static int wait_loop(void* arg){
	while(waitLoop){
		uint8_t id = *((uint8_t*)arg);
		if(!accepted){
			break;
		}

		if(accepted[id].count){

			if(accepted[id].oneFunction){
				--accepted[id].count;
				accepted[id].work[0](accepted[id].arg ? (accepted[id].oneArg ?
							*accepted[id].arg :
							accepted[id].arg[accepted[id].count]) : NULL);
			} else {
				--accepted[id].count;
				//printf("%zu\n", accepted[id].count);
				accepted[id].work[accepted[id].count](accepted[id].arg ? (accepted[id].oneArg ?
							*accepted[id].arg :
							accepted[id].arg[accepted[id].count]) : NULL);
			}
			if(!accepted[id].count){
				if(accepted[id].work){
					free(accepted[id].work);
					accepted[id].work = NULL;
	
				}

				if(accepted[id].arg){
					if(!accepted[id].oneArg){
						for(size_t i = 0; i < accepted[id].count; ++i){
							if(accepted[id].arg[i])
								free(accepted[id].arg[i]);
						}
						free(accepted[id].arg);

					} else {
						if(accepted[id].arg)
							free(accepted[id].arg);
					}
					
					
					accepted[id].arg = NULL;
				}
			}

		}


		if(!accepted[id].count){
			mtx_lock(&mutex);
			WORK* tmp = MA_VectorPopFront(vectorWorks);
			if(tmp){
				memcpy(accepted + id, tmp, sizeof(WORK));
				free(tmp);
			}
			mtx_unlock(&mutex);
		}

		//printf("%u\n", *((uint8_t*)arg));
		do {
			thrd_yield();
		} while(!MA_VectorGetCount(vectorWorks) && waitLoop && !accepted[id].count);
	}

	thrd_exit(0);
	return 0;
}


bool MT_Init(uint8_t Threads){
	if(!Threads){
		printf("WARNING: THREADS CANNOT BE 0, RETURNING\n");
		return false;
	}
	
	vectorWorks = MA_CreateVector(sizeof(WORK), Threads * 10);
	if(!vectorWorks){
		printf("ERROR THREADS: INIT: 0x21\n");
		return false;
	}
	accepted = calloc(Threads, sizeof(WORK));
	if(!accepted){
		size_t count;
		free(MA_DestroyVector(vectorWorks, &count));
		printf("ERROR THREADS: INIT: 0x22\n");
		return false;
	}

	mtx_init(&mutex, mtx_plain | mtx_recursive);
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
		waitLoop = false;
		for(size_t i = 0; i < countThreads; ++i){
			thrd_join(threads[i], NULL);
		}
		free(threads);
		threads = NULL;
	}
	if(threadsID) free(threadsID);
	
	if(vectorWorks){
		size_t count;
		WORK* tmp = MA_DestroyVector(vectorWorks, &count);
		free(tmp);
	}

	if(accepted){
		free(accepted);
	}
	mtx_destroy(&mutex);

}

void MT_AddWorks(size_t count, WORK* works){
	if(!init || !count || !works || !works[0].work) return;
	WORK* tmp = calloc(count, sizeof(WORK));
	memcpy(tmp, works, sizeof(WORK) * count);
	for(size_t i = 0; i < count; ++i){

		tmp[i].work = calloc(works[i].oneFunction ? 1 : works[i].count, sizeof(workFunction));
		memcpy(tmp[i].work, works[i].work, sizeof(workFunction) * 
				(works[i].oneFunction ? 1 : works[i].count));
		if(works[i].arg){
			if(tmp->oneArg){
				tmp[i].arg = calloc(1, works[i].bytesArg);
				tmp[i].arg[0] = malloc(works[i].bytesArg);
				memcpy(*tmp[i].arg, *works[i].arg, works[i].bytesArg);
			} else {
				tmp[i].arg = calloc(works[i].count, sizeof(workArg));
				workArg buff = malloc(works[i].bytesArg * works[i].count);
				for(size_t j = 0; j < works[i].count; ++j){
					tmp[i].arg[j] = buff + (j * works[i].bytesArg);
					memcpy(tmp[i].arg[j], works[i].arg[j], works[i].bytesArg);
				}
				printf("add\n");
			}
		}
		MA_VectorPushBack(vectorWorks, &tmp[i]);
	}

	free(tmp);

}

bool MT_IsInitied(){
	return init;
}

uint8_t MT_GetThreadsCount(){
	return countThreads;
}
