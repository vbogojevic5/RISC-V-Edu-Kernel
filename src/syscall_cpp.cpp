//
// Created by os on 7/28/23.
//

#include "../h/syscall_cpp.hpp"

void* operator new (size_t size){

    return MemoryAllocator::mem_alloc(size);

}

void* operator new[] (size_t size){

    return MemoryAllocator::mem_alloc(size);

}

void operator delete (void* p){

    MemoryAllocator::mem_free(p);

}

void operator delete[] (void* p){

    MemoryAllocator::mem_free(p);

}

void Thread::dispatch() {
    thread_dispatch();
}

void Thread::join() {
    thread_join(myHandle);
}

int Thread::start() {
    if(body){
        return thread_create(&myHandle, body, arg);
    }else{
        return thread_create(&myHandle, runWrapp, this);
    }
}

Thread::~Thread() {
    //
}

int Thread::sleep(time_t time) {
    return time_sleep(time);
}

Thread::Thread() {
    body = nullptr;
    arg = nullptr;
}

Thread::Thread(void (*body)(void *), void *arg) {
    this->body = body;
    this->arg = arg;
}

void Thread::runWrapp(void * a) {
    Thread* t = (Thread*) a;
    t->run();
}

Semaphore::Semaphore(unsigned int init) {
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore() {
    sem_close(myHandle);
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

PeriodicThread::PeriodicThread(time_t period) {
    this->period = period;
}

void PeriodicThread::run() {
    while(period!=0){
        this->periodicActivation();
        time_sleep(period);
    }
}

void PeriodicThread::terminate() {
    this->period = 0;
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}
