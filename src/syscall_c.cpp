//
// Created by os on 8/15/25.
#include "../h/syscall_c.h"
#include "../lib/console.h"

void* mem_alloc(size_t size)
{
    void* addr;
    size_t numBlocks = size / MEM_BLOCK_SIZE + (size % MEM_BLOCK_SIZE != 0 ? 1 : 0);

    __asm__ volatile("mv a1, %0" : : "r"(numBlocks));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_MEM_ALLOC));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(addr));
    return addr;
}

int mem_free(void* addr)
{
    int ret;
    __asm__ volatile("mv a1, %0" : : "r"(addr));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_MEM_FREE));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));
    return ret;
}
size_t mem_get_free_space()
{
    size_t ret;
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_GET_MEM_FREE_SPACE));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));

    return ret;
}

size_t mem_get_largest_free_block()
{
    size_t ret;
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_GET_LARGEST_FREE_BLOCK));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));

    return ret;
}

int thread_create(thread_t* handle, void (*start_routine)(void*), void* arg)
{
    int ret;
    uint64* stack = (uint64*)MemoryAllocator::mem_alloc(DEFAULT_STACK_SIZE * sizeof(uint64));
    if (!stack)
    {
        return -1;
    }
    __asm__ volatile("mv a4, %0" : : "r"(stack));
    __asm__ volatile("mv a3, %0" : : "r"(arg));
    __asm__ volatile("mv a2, %0" : : "r"(start_routine));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_THREAD_CREATE));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));
    return ret;
}

int thread_exit()
{
    int ret;
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_THREAD_EXIT));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));

    return ret;
}

void thread_dispatch()
{
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_THREAD_DISPATCH));
    __asm__ volatile("ecall");
}

int sem_open(sem_t* handle, unsigned init)
{
    int ret=0;
    __asm__ volatile("mv a2, %0" : : "r"(init));
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_SEM_OPEN));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(handle));
    if (!handle) ret= -1;
    return ret;
}

int sem_close(sem_t handle)
{
    int ret;
    __asm__ volatile("mv a1, %0" : : "r"(handle));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_SEM_CLOSE));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));
    return ret;
}

int sem_wait(sem_t id)
{
    int ret;
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_SEM_WAIT));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));
    __asm__ volatile("mv a1, a0");
    return ret;
}

int sem_signal(sem_t id)
{
    int ret;
    __asm__ volatile("mv a1, %0" : : "r"(id));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_SEM_SIGNAL));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));
    return ret;
}


char getc()
{
    char ret;
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_GETC));
    __asm__ volatile("ecall");
    __asm__ volatile("mv  %0, a0" : "=r"(ret));
    return ret;
}

void putc(char c)
{
    __asm__ volatile("mv a1, %0" : : "r"(c));
    __asm__ volatile("li a0, %0" : : "i"(SYSCALL_PUTC));
    __asm__ volatile("ecall");
}
// void print_sstatus()
// {
//     __asm__ volatile("li a0, %0" : : "i"(0x40));
//     __asm__ volatile("ecall");
// }
int time_sleep(time_t sleep_time) { return 0; }

void kernelMode()
{
    __asm__ volatile ("mv a0, %0" : : "r" (SYSCALL_SWITCH_MODE));
    __asm__ volatile ("ecall");
}
