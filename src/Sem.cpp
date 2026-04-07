//
// Created by os on 8/2/23.
//

#include "../h/Sem.h"

void *Sem::operator new(size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void *Sem::operator new[](size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void Sem::operator delete(void *p) {
    MemoryAllocator::mem_free(p);
}

void Sem::operator delete[](void *p) {
    MemoryAllocator::mem_free(p);
}

Sem::Sem(int v) {
    val = v;
    blocked = new Queue();
}

Sem* Sem::createSem(int init) {
    return new Sem(init);
}

void Sem::waitSem() {
    if(--val<0) {
        block();
    }
}

void Sem::signalSem() {
    if(++val<=0) {
        unblock();
    }
}

int Sem::getVal() const{
    return val;
}

void Sem::block(){
    blocked->put(TCB::running);
    /*TCB* curr = blocked;
    if(!curr) {
        curr = TCB::running;
    }else{
        while(curr->getNext()){
            curr = curr->getNext();
        }
        curr->setNext(TCB::running);
        curr = curr->getNext();
        curr->setNext(nullptr);
    }*/
    TCB::running->setBlocked(true);
    TCB::dispatch();
}

void Sem::unblock() {
    TCB* t = blocked->get();
    /*if (blocked == nullptr) {
        return;
    }

    TCB* currentTCB = blocked;
    blocked = blocked->getNext();*/
    if(t){
        t->setNext(nullptr);
        t->setBlocked(false);
        Scheduler::put(t);
    }
}

void Sem::closeSem() {
    /*TCB* curr = blocked;
    while(curr){
        curr->setBlocked(false);
        curr = blocked->getNext();
        Scheduler::put(curr);
    }*/
    TCB* curr = blocked->get();
    while(curr){
        curr->setBlocked(false);
        Scheduler::put(curr);
        curr = blocked->get();
    }
}