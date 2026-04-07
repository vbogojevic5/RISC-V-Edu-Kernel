#include "../lib/console.h"
#include "../h/Riscv.h"
#include "../h/syscall_c.hpp"
#include "../h/syscall_cpp.hpp"

extern "C" void interruptH();

Semaphore* sem1;

void fun(void* arg){
    for(int i=0; i<10;i++){
        putc('1');
    }
    sem1->signal();
}

void fun2(void* arg){
    for(int i=0; i<10;i++){
        __putc('2');
        if(i%2) Thread::dispatch();
    }
    //sem1->signal();
}

void userMain();

void mainWrapper(void* arg){
    userMain();
    sem1->signal();
}

void main(){

    Riscv::w_stvec((uint64)interruptH | 1);
    Cons::init();
    //Thread* t1;
    //t1 = new Thread(fun, nullptr);
    //t2 = new Thread(fun2, nullptr);
    //t1->start();
    //t2->start();
    thread_t nit1;
    thread_create(&nit1, mainWrapper, nullptr);
    sem1 = new Semaphore(0);
    //t1->join();
    //t2->join();
    sem1->wait();
    //time_sleep(50);
}


