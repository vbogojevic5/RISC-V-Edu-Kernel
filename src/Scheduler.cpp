//
// Created by os on 7/28/23.
//

#include "../h/Scheduler.h"

TCB* Scheduler::head = nullptr;
bool Scheduler::hasPut = false;

TCB *Scheduler::get() {
    TCB* currentTCB = head;
    TCB* prev = nullptr;
    while(currentTCB && currentTCB->isJoined()){
        prev = currentTCB;
        currentTCB = currentTCB->getNext();
    }
    if (currentTCB == nullptr) {
        return TCB::dispatcher;
    }
    if(prev){
        prev->setNext(currentTCB->getNext());
    }else{
        head = currentTCB->getNext();
    }
    currentTCB->setNext(nullptr);
    if(currentTCB==TCB::putThread) {
        Scheduler::hasPut = false;
    }
    return currentTCB;
}

void Scheduler::put(TCB *tcb) {
    if (tcb == nullptr) {
        return;
    }

    if(tcb == TCB::putThread && hasPut){
        return;
    }

    if(tcb == TCB::dispatcher){
        return;
    }

    if(tcb==TCB::putThread){
        Scheduler::hasPut = true;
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
