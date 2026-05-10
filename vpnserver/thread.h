#ifndef THREAD_H
#define THREAD_H

#include "def.h"
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <netinet/ip.h>
#include "map.h"

typedef void* (*thread_func_t)(void*);

typedef struct {
	int thread_id;
	char param[128];
} ThreadParams;

void* Alloc_IP_Thread(void* arg);
void* Alloc_Thread(void* arg);
pthread_t start_thread(thread_func_t thread_func, ThreadParams* param);
#endif
