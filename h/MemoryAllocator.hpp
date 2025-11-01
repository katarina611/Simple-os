//
// Created by os on 8/15/25.
//

#ifndef PROJECT_BASE_V1_1_MEMORYALLOCATOR_HPP
#define PROJECT_BASE_V1_1_MEMORYALLOCATOR_HPP
#include "../lib/hw.h"

extern const void* HEAP_START_ADDR;
extern const void* HEAP_END_ADDR;
extern const size_t MEM_BLOCK_SIZE;

class MemoryAllocator
{
private:
    struct MemBlock
    {
        MemBlock *next = nullptr, *prev = nullptr;
        size_t size; // u broju blokova
    };

    static MemBlock* freeHead;
    static MemBlock* allocHead;

public:
    MemoryAllocator()
    {
    }

    static void* mem_alloc(size_t size);

    static int mem_free(void* mem);

    static size_t mem_get_free_space();
    static size_t mem_get_largest_free_block();
    static void tryToJoin(MemBlock* cur);

    virtual ~MemoryAllocator()
    {
    }

    static void initMemory()
    {
        freeHead = (MemBlock*)HEAP_START_ADDR;
        freeHead->size = ((char*)HEAP_END_ADDR - (char*)HEAP_START_ADDR - sizeof(MemBlock)) / MEM_BLOCK_SIZE;
    }
};

#endif //PROJECT_BASE_V1_1_MEMORYALLOCATOR_HPP
