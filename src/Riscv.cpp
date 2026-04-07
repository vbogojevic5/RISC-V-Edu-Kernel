//
// Created by os on 7/26/23.
//

#include "../h/Riscv.h"

void Riscv::popSppSpie()
{
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("li t0, 256");
    __asm__ volatile ("csrc sstatus, t0");
    __asm__ volatile ("sret");
}

void Riscv::interrupt_handler() {
    uint64 scause = r_scause();
    if(scause != 8 && scause != 9) {
        return;
    }

    volatile uint64 sepc = r_sepc() + 4;
    volatile uint64 sstatus = r_sstatus();

    int value;
    __asm__ volatile ("mv %[value], a0" : [value] "=r"(value));

    switch(value){

        case 0x01:
            size_t size;
            __asm__ volatile ("mv %[size], a1" : [size] "=r"(size));
            MemoryAllocator::mem_alloc(size);
            break;
        case 0x02:
            void* pointer;
            __asm__ volatile ("mv %[pointer], a1" : [pointer] "=r"(pointer));
            MemoryAllocator::mem_free(pointer);
            break;
        case 0x11:
            TCB** thread;
            void (*f)(void*);
            void* ar;
            uint64 *stack;
            __asm__ volatile ("mv %[thread], a1" : [thread] "=r"(thread));
            __asm__ volatile ("mv %[f], a2" : [f] "=r"(f));
            __asm__ volatile ("mv %[ar], a6" : [ar] "=r"(ar));
            __asm__ volatile ("mv %[stack], a7" : [stack] "=r"(stack));
            *thread = TCB::createThread(f, ar, stack);
            Scheduler::put(*thread);
            break;
        case 0x12:
            TCB::exitThread();
            break;
        case 0x13:
            TCB::dispatch();
            break;
        case 0x14:
            TCB* thread2;
            __asm__ volatile ("mv %[thread2], a1" : [thread2] "=r"(thread2));
            TCB::running->joinThread(thread2);
            break;
        case 0x21:
            Sem** s;
            int init;
            __asm__ volatile ("mv %[s], a1" : [s] "=r"(s));
            __asm__ volatile ("mv %[init], a2" : [init] "=r"(init));
            *s = Sem::createSem(init);
            break;
        case 0x22:
            Sem* s4;
            __asm__ volatile ("mv %[s4], a1" : [s4] "=r"(s4));
            s4->closeSem();
            break;
        case 0x23:
            Sem* s1;
            __asm__ volatile ("mv %[s1], a1" : [s1] "=r"(s1));
            s1->waitSem();
            break;
        case 0x24:
            Sem* s2;
            __asm__ volatile ("mv %[s2], a1" : [s2] "=r"(s2));
            s2->signalSem();
            break;
        case 0x31:
            time_t t;
            __asm__ volatile ("mv %[t], a1" : [t] "=r"(t));
            TCB::sleepThread(t);
            break;
        case 0x41:
            Cons::getIn();
            break;
        case 0x42:
            char c;
            __asm__ volatile ("mv %[c], a1" : [c] "=r"(c));
            Cons::putOut(c);
            break;
    }

    w_sepc(sepc);
    w_sstatus(sstatus);
}

void Riscv::timer_handler(){
    uint64 volatile sepc = r_sepc();
    uint64 volatile sstatus = r_sstatus();
    mc_sip(SIP_SSIP);
    TCB::timeSliceCounter++;
    TCB::updateSleeps();
    if (TCB::timeSliceCounter >= TCB::running->getTimeSlice())
    {
        TCB::dispatch();
    }
    w_sstatus(sstatus);
    w_sepc(sepc);
}

void Riscv::consoleHandler(){
    int p = plic_claim();
    if(p!=10){
        plic_complete(p);
        return;
    }

    uint64 volatile sepc = r_sepc();
    uint64 volatile sstatus = r_sstatus();


    if(!Cons::flag){
        Scheduler::put(TCB::putThread);
        Cons::flag = true;
    }

    while((*(char*)CONSOLE_STATUS) & 0x01) {
        Cons::putIn(*((char*) CONSOLE_RX_DATA));
    }

    plic_complete(p);
    w_sstatus(sstatus);
    w_sepc(sepc);

    //::console_handler();
}