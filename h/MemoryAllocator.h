//
// Created by os on 7/22/23.
//

#ifndef PROJECT_BASE_MEMORYALLOCATOR_H
#define PROJECT_BASE_MEMORYALLOCATOR_H
#include "../lib/hw.h"
#include "../lib/mem.h"

class MemoryAllocator{
private:
    struct MemoryBlock {
        MemoryBlock* next;
        MemoryBlock* previous;
        size_t size;
        bool isFree = true;
    };

    static MemoryBlock* head;

    static size_t roundBlockSize(size_t size);
public:

    static void* mem_alloc(size_t size);

    static int mem_free(void* pointer);
};


#endif //PROJECT_BASE_MEMORYALLOCATOR_H
