#include "../h/MemoryAllocator.hpp"

MemoryAllocator::MemBlock* MemoryAllocator::freeHead = nullptr;
MemoryAllocator::MemBlock* MemoryAllocator::allocHead = nullptr;


void* MemoryAllocator::mem_alloc(size_t size)
{
    if (size == 0 || freeHead == nullptr) return nullptr;

    size_t sizeBlocks = ((size + sizeof(MemBlock)) / MEM_BLOCK_SIZE)+(((size + sizeof(MemBlock)) % MEM_BLOCK_SIZE)>0?1:0);

    MemBlock *best = nullptr, *cur = freeHead;
    while (cur)
    {
        if (cur->size >= sizeBlocks && (!best || cur->size < best->size)) best = cur;
        cur = cur->next;
    }
    if (!best) return nullptr;

    bool canSplit = (best->size >= sizeBlocks + 1);

    if (canSplit)
    {
        char* newFreeAddr = (char*)best + sizeBlocks * MEM_BLOCK_SIZE;
        MemBlock* newFree = (MemBlock*)newFreeAddr;


        newFree->size = best->size - sizeBlocks ;
        newFree->prev = best->prev;
        newFree->next = best->next;
        if (newFree->prev) newFree->prev->next = newFree;
        else freeHead = newFree;
        if (newFree->next) newFree->next->prev = newFree;

        best->size = sizeBlocks;
        best->prev = best->next = nullptr;
    }
    else
    {
        if (best->prev) best->prev->next = best->next;
        else freeHead = best->next;
        if (best->next) best->next->prev = best->prev;
        best->prev = best->next = nullptr;
    }

    if (!allocHead)
    {
        allocHead = best;
    }
    else
    {
        MemBlock* a = allocHead;
        while (a->next) a = a->next;
        a->next = best;
        best->prev = a;
        best->next = nullptr;
    }

    return (char*)best + sizeof(MemBlock);
}

int MemoryAllocator::mem_free(void* addr)
{
    if (!addr) return -1;

    MemBlock* blk = (MemBlock*)((char*)addr - sizeof(MemBlock));
    if ((char*)blk < (char*)HEAP_START_ADDR || (char*)blk >= (char*)HEAP_END_ADDR) return -1;

    MemBlock* cur = allocHead;
    while (cur && cur != blk) cur = cur->next;
    if (!cur) return -1;

    if (cur->prev) cur->prev->next = cur->next;
    else allocHead = cur->next;
    if (cur->next) cur->next->prev = cur->prev;
    cur->prev = cur->next = nullptr;

    tryToJoin(cur);
    return 0;
}



void MemoryAllocator::tryToJoin(MemBlock* cur)
{
    if (!freeHead)
    {
        freeHead = cur;
        cur->prev = cur->next = nullptr;
        return;
    }

    MemBlock* it = freeHead;
    MemBlock* before = nullptr;
    while (it && it < cur)
    {
        before = it;
        it = it->next;
    }

    cur->prev = before;
    cur->next = it;
    if (before) before->next = cur;
    else freeHead = cur;
    if (it) it->prev = cur;

    //spoj sa prethodnim
    if (cur->prev)
    {
        char* prevEnd = (char*)cur->prev +  cur->prev->size * MEM_BLOCK_SIZE;
        if (prevEnd == (char*)cur)
        {
            cur->prev->size +=  cur->size;
            cur->prev->next = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            cur = cur->prev;
        }
    }
    //spoj sa sl
    if (cur->next)
    {
        char* curEnd = (char*)cur + cur->size * MEM_BLOCK_SIZE;
        if (curEnd == (char*)cur->next)
        {
            cur->size += cur->next->size;
            cur->next = cur->next->next;
            if (cur->next) cur->next->prev = cur;
        }
    }
}

size_t MemoryAllocator::mem_get_free_space()
{
    MemBlock* cur = freeHead;
    size_t space=0;
    while(cur){
        space+=cur->size;
        cur=cur->next;
    }
    return space*MEM_BLOCK_SIZE;
}

size_t MemoryAllocator::mem_get_largest_free_block()
{
    MemBlock* cur = freeHead;
    size_t max=cur->size;
    while(cur){
        if(max<cur->size)
        {
            max=cur->size;
        }
        cur=cur->next;
    }
    return max*MEM_BLOCK_SIZE;
}

