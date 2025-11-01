//
// Created by os on 8/17/25.
//
#include "../h/MemoryAllocator.hpp"
#include "../h/Scheduler.hpp"
#include "../h/kSemaphore.hpp"
#include "../h/TCB.hpp"
#include "../h/codes.hpp"
#include "../lib/console.h"
#include "../lib/hw.h"
#include"../test/printing.hpp"

extern "C" void handleSupervisorTrap()
{
    uint64 scause, sepc, status, syscall_id;

    __asm__ volatile("csrr %0, scause" : "=r"(scause));
    __asm__ volatile("csrr %0, sepc" : "=r"(sepc));
    __asm__ volatile("csrr %0, sstatus" : "=r"(status));

    if (scause == 0x8UL || scause == 0x9UL)
    {
        __asm__ volatile("mv %0, a0" : "=r"(syscall_id));

        switch (syscall_id)
        {
        case SYSCALL_MEM_ALLOC:
            {
                size_t size;
                __asm__ volatile("mv %0, a1" : "=r"(size));
                size *= MEM_BLOCK_SIZE;
                void* addr = MemoryAllocator::mem_alloc(size);
                __asm__ volatile("sw %0, 80(fp)" : : "r"(addr));
                break;
            }

        case SYSCALL_MEM_FREE:
            {
                void* addr;
                __asm__ volatile("mv %0, a1" : "=r"(addr));
                int ret = MemoryAllocator::mem_free(addr);
                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
            }
		case SYSCALL_GET_MEM_FREE_SPACE:
			{
                size_t ret = MemoryAllocator::mem_get_free_space();
                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
			}
		case SYSCALL_GET_LARGEST_FREE_BLOCK:
			{
                size_t ret = MemoryAllocator::mem_get_largest_free_block();
                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;

			}
        case SYSCALL_THREAD_CREATE:
            {
                TCB* tcb;
                TCB** handle;
                TCB::Body body;
                void* arg;
                uint64* stack;
                int ret = 0;

                __asm__ volatile("ld %0, 88(fp)" : "=r"(handle));
                __asm__ volatile("ld %0, 96(fp)" : "=r"(body));
                __asm__ volatile("ld %0, 104(fp)" : "=r"(arg));
                __asm__ volatile("ld %0, 112(fp)" : "=r"(stack));

                tcb = TCB::createThread(body, arg, stack);
                if (tcb)
                {
                    *handle = tcb;
                    Scheduler::put(*handle);
                }
                else
                    ret = -1;
                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
            }
        case SYSCALL_THREAD_EXIT:
            {
                int ret = 0;
                if (!TCB::running->isFinished())
                {
                    ret = -1;
                }
                TCB::running->setFinished(true);
                TCB::dispatch();
                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
            }

        case SYSCALL_THREAD_DISPATCH:
            {
                TCB::dispatch();
                break;
            }

        case SYSCALL_SEM_OPEN:
            {
                kSemaphore** handle;
                unsigned init;

                __asm__ volatile("ld %0, 88(fp)" : "=r"(handle));
                __asm__ volatile("ld %0, 96(fp)" : "=r"(init));

                kSemaphore* sem = kSemaphore::createkSemaphore(init);
                *handle = sem;
                __asm__ volatile("sw %0, 80(fp)" : : "r"(handle));
                break;
            }

        case SYSCALL_SEM_CLOSE:
            {
                kSemaphore* semHandle;
                int ret = 0;
                __asm__ volatile("ld %0, 88(fp)" : "=r"(semHandle));

                if (semHandle)
                {
                    ret = semHandle->close();
                    ret += MemoryAllocator::mem_free(semHandle);
                }
                else
                    ret = -1;

                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
            }

        case SYSCALL_SEM_WAIT:
            {
                kSemaphore* semHandle;
                int ret = 0;
                __asm__ volatile("ld %0, 88(fp)" : "=r"(semHandle));

                if (semHandle)
                    ret = semHandle->wait();
                else
                    ret = -1;

                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
            }

        case SYSCALL_SEM_SIGNAL:
            {
                kSemaphore* semHandle;
                int ret = 0;
                __asm__ volatile("ld %0, 88(fp)" : "=r"(semHandle));

                if (semHandle)
                    ret = semHandle->signal();
                else
                    ret = -1;

                __asm__ volatile("sw %0, 80(fp)" : : "r"(ret));
                break;
            }

        case SYSCALL_GETC:
            {
                char c = __getc();
                __asm__ volatile("sw %0, 80(fp)" : : "r"(c));
                break;
            }

        case SYSCALL_PUTC:
            {
                char c;
                __asm__ volatile("ld %0, 88(fp)" : "=r"(c));
                __putc(c);
            }

        case SYSCALL_SWITCH_MODE:
            {
                status |= SSTATUS_SPIE;
                status &= ~SSTATUS_SPP;
                break;
            }
            /*case 0x40:
                {
                    printInt(status);
                    break;
                }*/
        }
        __asm__ volatile("csrw sepc, %0" : : "r"(sepc + 4));
        __asm__ volatile("csrw sstatus, %0" : : "r"(status));
    }

    else if (scause == 0x8000000000000001UL)
    {
        __asm__ volatile("csrc sip, 2");
    }
    else if (scause == 0x8000000000000009UL)
    {
        console_handler();
    }
    else
    {
        printString("Error: scause =  ");
        printInt(scause);
        printString("\n");
    }
}
