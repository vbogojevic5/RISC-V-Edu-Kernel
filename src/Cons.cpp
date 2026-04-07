//
// Created by os on 8/14/23.
//

#include "../h/Cons.h"

bool Cons::flag = false;

void *Buff::operator new(size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void *Buff::operator new[](size_t size) {
    return MemoryAllocator::mem_alloc(size);
}

void Buff::operator delete(void *p) {
    MemoryAllocator::mem_free(p);
}

void Buff::operator delete[](void *p) {
    MemoryAllocator::mem_free(p);
}

Buff* Cons::inputBuffer = nullptr;
Buff* Cons::outputBuffer = nullptr;

Buff::Buff() : cap(101), head(0), tail(0) {
    buffer = (char *)MemoryAllocator::mem_alloc(sizeof(char) * cap);
    sem_open(&itemAvailable, 0);
    sem_open(&spaceAvailable, 100);
    sem_open(&mutexHead, 1);
    sem_open(&mutexTail, 1);
}

Buff::~Buff() {
    mem_free(buffer);
    sem_close(itemAvailable);
    sem_close(spaceAvailable);
    sem_close(mutexTail);
    sem_close(mutexHead);
}

void Buff::put(char val) {
    sem_wait(spaceAvailable);

    sem_wait(mutexTail);
    buffer[tail] = val;
    tail = (tail + 1) % cap;
    sem_signal(mutexTail);

    sem_signal(itemAvailable);

}

char Buff::get() {
    sem_wait(itemAvailable);

    sem_wait(mutexHead);

    char ret = buffer[head];
    head = (head + 1) % cap;
    sem_signal(mutexHead);

    sem_signal(spaceAvailable);

    return ret;
}

int Buff::getCnt() {
    int ret;

    sem_wait(mutexHead);
    sem_wait(mutexTail);

    if (tail >= head) {
        ret = tail - head;
    } else {
        ret = cap - head + tail;
    }

    sem_signal(mutexTail);
    sem_signal(mutexHead);

    return ret;
}

void Cons::putIn(char c) {
    inputBuffer->put(c);
}

char Cons::getOut() {
    return outputBuffer->get();
}

char Cons::getIn() {
    return inputBuffer->get();
}

void Cons::putOut(char c) {
    outputBuffer->put(c);
}

void Cons::putcc(void*) {
    while(1) {
        while ((*(char*)CONSOLE_STATUS) & 0x20) {
            (*(char *) CONSOLE_TX_DATA) = getOut();
        }
        Cons::flag = false;
        TCB::dispatch();
    }
}

void Cons::init() {
    inputBuffer = new Buff();
    outputBuffer = new Buff();
}
