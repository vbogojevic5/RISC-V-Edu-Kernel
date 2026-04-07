//
// Created by os on 8/2/23.
//

#ifndef PROJECT_BASE_SEM_H
#define PROJECT_BASE_SEM_H
#include "../lib/hw.h"
#include "./TCB.h"
#include "syscall_c.hpp"
#include "./Queue.h"

class Queue;
class Sem{
private:
    int val;
    Queue* blocked;
public:
    Sem(int v);

    static Sem* createSem(int);

    void waitSem();
    void signalSem();

    void closeSem();

    int getVal() const;

    void* operator new (size_t size);

    void* operator new[] (size_t size);

    void operator delete (void* p);

    void operator delete[] (void* p);
protected:
    void block();
    void unblock();

};



#endif //PROJECT_BASE_SEM_H
