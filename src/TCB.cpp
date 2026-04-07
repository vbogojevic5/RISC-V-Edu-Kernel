//
// Created by os on 7/28/23.
//

#include "../h/TCB.h"

uint64 TCB::timeSliceCounter = 0;

TCB *TCB::running = nullptr;

TCB *TCB::dispatcher = nullptr;

TCB *TCB::sleepHead = nullptr;

TCB *TCB::putThread = nullptr;

int TCB::staticID = 0;

TCB::TCB(){
    sleepTime = 0;
    body = nullptr;
    args = nullptr;
    stack = nullptr;
    finished = false;
    blocked = false;
    timeSlice = DEFAULT_TIME_SLICE;
}

TCB::TCB(Body b, void* a, void* stack_space, uint64 time_slice) {
    sleepTime = 0;
    body = b;
    args = a;
    stack = (uint64*) stack_space;
    finished = false;
    blocked = false;
    context.ra = (uint64)&threadWrapper;
    context.sp = (uint64) stack;
    timeSlice = time_slice;
}

TCB *TCB::getNext() const {
    return next;
}

void TCB::setNext(TCB *nextTCB) {
    next = nextTCB;
}

bool TCB::isFinished() const {
    return finished;
}

bool TCB::isBlocked() const {
    return blocked;
}

void TCB::dispatch() {
    TCB *old = running;
    TCB::timeSliceCounter = 0;
    if (!old->isFinished() && !old->isBlocked() && old!=TCB::dispatcher) { Scheduler::put(old); }
    running = Scheduler::get();
    if(!running) {
        running = old;
    }
    else{
        TCB::contextSwitch(&old->context, &running->context);
    }
}

void TCB::setFinished(bool b) {
    finished = b;
}

void TCB::setBlocked(bool b) {
    blocked = b;
}

void TCB::threadWrapper() {
    Riscv::popSppSpie();
    running->body(running->args);
    thread_exit();
}

void *TCB::operator new(size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void *TCB::operator new[](size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void TCB::operator delete(void *p) {
    MemoryAllocator::mem_free(p);
}

void TCB::operator delete[](void *p) {
    MemoryAllocator::mem_free(p);
}

TCB* TCB::createThread (TCB::Body b, void* a, uint64* stack_space) {
    if(!running){
        TCB* main = new TCB(nullptr, nullptr, nullptr, DEFAULT_TIME_SLICE);
        running = main;
        thread_create(&dispatcher, dis, nullptr);
        thread_create(&putThread, Cons::putcc, nullptr);
    }
    return new TCB(b,a,stack_space,DEFAULT_TIME_SLICE);
}

void TCB::dis(void*) {
    while(true){ }
}

int TCB::exitThread() {
    if(!running) {
        return -1;
    }
    else {
        running->setFinished(true);
        TCB::dispatch();
        return 0;
    }
}

uint64 TCB::getTimeSlice() const {
    return timeSlice;
}

void TCB::updateSleeps() {
    TCB* curr = sleepHead;
    TCB* old = nullptr;
    while(curr){
        if(--curr->sleepTime <= 0) {
            if(curr==sleepHead){
                sleepHead = sleepHead->getNext();
            }else{
                old->setNext(curr->getNext());
            }
            curr->setNext(nullptr);
            curr->setBlocked(false);
            Scheduler::put(curr);
        }
        old = curr;
        curr = curr->getNext();
    }
}

int TCB::sleepThread(time_t time) {
    if(time==0) {
        return 0;
    }
    running->sleepTime = (uint64) time;
    if(!sleepHead){
        sleepHead = running;
    }else{
        running->setNext(sleepHead);
        sleepHead = running;
    }
    running->setBlocked(true);
    TCB::dispatch();
    return 0;
}

void TCB::joinThread(TCB * t) {
    TCB::running->setWaitingFor(t);
    TCB::dispatch();
}

void TCB::setWaitingFor(TCB* t){
    this->waitingFor = t;
}

bool TCB::isJoined() {
    if(!waitingFor){
        return false;
    }
    return !waitingFor->isFinished();
}

