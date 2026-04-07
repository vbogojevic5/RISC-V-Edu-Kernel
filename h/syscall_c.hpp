//
// Created by os on 7/26/23.
//

#ifndef PROJECT_BASE_SYSCALL_C_H
#define PROJECT_BASE_SYSCALL_C_H
#include "../lib/hw.h"
#include "./MemoryAllocator.h"
#include "./TCB.h"
#include "./Sem.h"
#include "../lib/console.h"

void* mem_alloc (size_t size);

int mem_free (void* p);

class TCB;
typedef TCB* thread_t;
int thread_create (
        thread_t* handle,
        void(*start_routine)(void*),
        void* arg
);

int thread_exit ();

void thread_dispatch ();

void thread_join (
        thread_t handle
);

class Sem;
typedef Sem* sem_t;
int sem_open (
        sem_t* handle,
        unsigned init
);


int sem_close (sem_t handle);

int sem_wait (sem_t id);

int sem_signal (sem_t id);

typedef unsigned long time_t;
int time_sleep (time_t);

const int EOF = -1;
char getc ();

void putc (char);

#endif //PROJECT_BASE_SYSCALL_C_H
