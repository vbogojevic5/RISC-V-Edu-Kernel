//
// Created by os on 7/22/23.
//

#include "../h/MemoryAllocator.h"

MemoryAllocator::MemoryBlock* MemoryAllocator::head = nullptr;


size_t MemoryAllocator::roundBlockSize(size_t size) {
    return ((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE) * MEM_BLOCK_SIZE;
}

void* MemoryAllocator::mem_alloc(size_t size) {
    size_t blockSize = roundBlockSize(size);

    // If the memory pool is empty, initialize it
    if (!head) {
        head = (MemoryBlock*)(HEAP_START_ADDR);
        head->next = nullptr;
        head->previous = nullptr;
        head->size = (uint64)HEAP_END_ADDR - (uint64)HEAP_START_ADDR - sizeof(MemoryBlock);
        head->isFree = true;
    }

    MemoryBlock* currentBlock = head;

    while (currentBlock) {
        if (currentBlock->isFree && currentBlock->size >= blockSize) {
            if (currentBlock->size >= blockSize + sizeof(MemoryBlock) + MEM_BLOCK_SIZE) {
                // Split the block into two blocks (allocated and free)
                MemoryBlock* newFreeBlock = (MemoryBlock*)((size_t)(currentBlock) + blockSize + sizeof(MemoryBlock)); //?
                newFreeBlock->next = currentBlock->next;
                newFreeBlock->previous = currentBlock;
                newFreeBlock->size = currentBlock->size - blockSize - sizeof(MemoryBlock); //?
                newFreeBlock->isFree = true;

                currentBlock->next = newFreeBlock;
                currentBlock->size = blockSize;
            }

            currentBlock->isFree = false;
            return (void*)((size_t)(currentBlock) + sizeof(MemoryBlock));
        }

        currentBlock = currentBlock->next;
    }

    return nullptr;
    //return __mem_alloc(blockSize);
}

int MemoryAllocator::mem_free(void* pointer) {
    if (!pointer)
        return -1;

    MemoryBlock* blockToFree = (MemoryBlock*)((uint64)(pointer) - sizeof(MemoryBlock));

    if (blockToFree->isFree)
        return -1;

    blockToFree->isFree = true;

    // Merge contiguous free blocks
    MemoryBlock* currentBlock = head;
    while (currentBlock) {
        if (currentBlock->isFree && currentBlock->next && currentBlock->next->isFree) {
            currentBlock->size += currentBlock->next->size + sizeof(MemoryBlock);
            currentBlock->next = currentBlock->next->next;
            if(currentBlock->next)
                currentBlock->next->previous = currentBlock;
        }
        currentBlock = currentBlock->next;
    }

    return 0;
    //return __mem_free(pointer);
}