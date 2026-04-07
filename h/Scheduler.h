//
// Created by os on 7/28/23.
//

#ifndef PROJECT_BASE_SCHEDULER_H
#define PROJECT_BASE_SCHEDULER_H
#include "./TCB.h"

class TCB;
class Scheduler{
private:
    static TCB* head;

public:
    static bool hasPut;
    static TCB* get();
    static void put(TCB* tcb);
};


#endif //PROJECT_BASE_SCHEDULER_H
