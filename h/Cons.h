//
// Created by os on 8/14/23.
//

#ifndef PROJECT_BASE_V1_1_CONS_H
#define PROJECT_BASE_V1_1_CONS_H
#include "./syscall_c.hpp"

typedef Sem* sem_t;
class Buff;
class Cons {
private:
    static Buff* inputBuffer;
    static Buff* outputBuffer;

public:
    Cons();

    ~Cons() {}

    static void putIn(char c);
    static char getIn();
    static void putOut(char c);
    static char getOut();

    static void init();

    static void putcc(void*);

    static bool flag;
};


class Buff {
private:
    int cap;
    char *buffer;
    int head, tail;

    sem_t itemAvailable;
    sem_t spaceAvailable;
    sem_t mutexHead;
    sem_t mutexTail;

public:
    void* operator new (size_t size);

    void* operator new[] (size_t size);

    void operator delete (void* p);

    void operator delete[] (void* p);

    Buff();
    ~Buff();

    void put(char val);
    char get();

    int getCnt();
};


#endif //PROJECT_BASE_V1_1_CONS_H
