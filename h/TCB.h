//
// Created by os on 7/28/23.
//

#ifndef PROJECT_BASE_TCB_H
#define PROJECT_BASE_TCB_H
#include "../lib/hw.h"
#include "./Scheduler.h"
#include "./Riscv.h"
#include "./syscall_c.hpp"

class TCB {
public:
    static TCB *running;
    static uint64 timeSliceCounter;
    static TCB* dispatcher;
    static TCB* sleepHead;
    static TCB* putThread;
    using Body = void (*)(void*);

    TCB* getNext() const;
    void setNext(TCB* nextTCB);

    bool isFinished() const;
    bool isBlocked() const;
    void setFinished(bool);
    void setBlocked(bool);
    static void dispatch();

    void* operator new (size_t size);

    void* operator new[] (size_t size);

    void operator delete (void* p);

    void operator delete[] (void* p);

    static TCB* createThread (Body b, void* a, uint64* stack_space);

    static int exitThread();

    void joinThread(TCB*);

    static void updateSleeps();

    static int sleepThread(time_t);

    uint64 getTimeSlice() const;

    void* args;

    void setWaitingFor(TCB* t);

    bool isJoined();

private:
    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    TCB* next;
    Body body;
    uint64 *stack;
    uint64 timeSlice;
    uint64 sleepTime;
    static int staticID;
    int id = staticID++;
    TCB* waitingFor = nullptr;

    bool finished;
    bool blocked;
    Context context;

    static void threadWrapper();
    static void contextSwitch(Context *oldContext, Context *runningContext);

    static void dis(void*);

    TCB();

    TCB(Body b, void* a, void* stack_space, uint64 time_slice);
};


#endif //PROJECT_BASE_TCB_H
