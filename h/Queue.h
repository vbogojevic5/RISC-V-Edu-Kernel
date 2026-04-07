//
// Created by os on 8/3/23.
//

#ifndef PROJECT_BASE_QUEUE_H
#define PROJECT_BASE_QUEUE_H
#include "./TCB.h"
#include "./Sem.h"

class Queue{
private:
    TCB* head;
public:
    Queue ();
    TCB* get();
    void put(TCB* tcb);

    void* operator new (size_t size);

    void* operator new[] (size_t size);

    void operator delete (void* p);

    void operator delete[] (void* p);
};


#endif //PROJECT_BASE_QUEUE_H
