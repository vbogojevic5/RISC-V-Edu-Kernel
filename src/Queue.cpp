//
// Created by os on 8/3/23.
//

#include "../h/Queue.h"

void *Queue::operator new(size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void *Queue::operator new[](size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void Queue::operator delete(void *p) {
    MemoryAllocator::mem_free(p);
}

void Queue::operator delete[](void *p) {
    MemoryAllocator::mem_free(p);
}

Queue::Queue() {
    head = nullptr;
}

TCB* Queue::get(){
    if (head == nullptr) {
        return nullptr;
    }

    TCB* currentTCB = head;
    head = head->getNext();
    currentTCB->setNext(nullptr);
    return currentTCB;
}

void Queue::put(TCB* tcb){
    if (tcb == nullptr) {
        return;
    }

    if (head == nullptr) {
        head = tcb;
        tcb->setNext(nullptr);
    } else {
        TCB* currentTCB = head;
        while (currentTCB->getNext() != nullptr) {
            currentTCB = currentTCB->getNext();
        }

        currentTCB->setNext(tcb);
        tcb->setNext(nullptr);
    }
}