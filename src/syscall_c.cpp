//
// Created by os on 7/26/23.
//

#include "../h/syscall_c.hpp"

void* mem_alloc (size_t size){

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x01");
    __asm__ volatile("ecall");
    void* r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int mem_free (void* p){

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x02");
    __asm__ volatile("ecall");
    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int thread_create(thread_t *handle, void (*start_routine)(void *), void *arg) {

    char* stack = (char*) MemoryAllocator::mem_alloc(DEFAULT_STACK_SIZE);
    stack += DEFAULT_STACK_SIZE - 1;

    __asm__ volatile("li a0, 0x11");

    __asm__ volatile("mv a1, %[handle]" : : [handle] "r" (handle));
    __asm__ volatile("mv a2, %[start_routine]" : : [start_routine] "r" (start_routine));
    __asm__ volatile("mv a6, %[arg]" : : [arg] "r" (arg));
    __asm__ volatile("mv a7, %[stack]" : : [stack] "r" (stack));

    __asm__ volatile("ecall");

    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int thread_exit() {

    __asm__ volatile("li a0, 0x12");
    __asm__ volatile("ecall");
    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

void thread_dispatch() {

    __asm__ volatile("li a0, 0x13");
    __asm__ volatile("ecall");

}

void thread_join (thread_t handle){

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x14");
    __asm__ volatile("ecall");

}

int sem_open (sem_t* handle, unsigned init){

    __asm__ volatile("mv a2, a1");
    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x21");
    __asm__ volatile("ecall");

    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int sem_close (sem_t handle){

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x22");
    __asm__ volatile("ecall");

    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int sem_wait (sem_t id) {

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x23");
    __asm__ volatile("ecall");

    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int sem_signal (sem_t id){

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x24");
    __asm__ volatile("ecall");

    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

int time_sleep(time_t) {

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x31");
    __asm__ volatile("ecall");

    int r;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (r));
    return r;

}

char getc () {

    __asm__ volatile("li a0, 0x41");
    __asm__ volatile("ecall");

    char ret;
    __asm__ volatile("mv %[ret], a0" : [ret] "=r" (ret));
    return ret;

}

void putc (char c){

    __asm__ volatile("mv a1, a0");
    __asm__ volatile("li a0, 0x42");
    __asm__ volatile("ecall");

}