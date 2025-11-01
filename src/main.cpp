//
// Created by os on 8/15/25.
//
#include "../lib/console.h"
#include "../lib/hw.h"
#include "../h/MemoryAllocator.hpp"
#include "../h/Scheduler.hpp"
#include "../h/TCB.hpp"
#include "../h/syscall_cpp.hpp"
#include "../test/printing.hpp"

extern "C" void supervisorTrap();
extern void userMain();

void test(void* args = nullptr)
{
    putc('a');
    thread_dispatch();
}


void userMainWrapper(void* arg)
{
    userMain();
}

thread_t usermain;

void main()
{
    // TCB::kernel = (TCB*)MemoryAllocator::mem_alloc(sizeof(TCB));
    // if (!TCB::kernel)
    //     return;
    // TCB::running = TCB::kernel;
    // TCB::idle = TCB::kernel;
    // __asm__ volatile("csrw stvec,%0": :"r" (&supervisorTrap));
    // switchUser();
    // thread_create(&usermain, &test, nullptr);
    // int a=0;
    // while(!usermain->isFinished())
    // {
    //     thread_dispatch();
    //     a++;
    //
    // }
    //__asm__ volatile ("csrs sstatus, %[mask]" : : [mask] "r"(SSTATUS_SIE));


    /*__asm__ volatile("csrw stvec,%0": :"r" (&supervisorTrap));
    switchUser();
    sem_t  sem;
    sem_open(&sem, 0);
    */

    MemoryAllocator::initMemory();
    TCB::kernel = (TCB*)MemoryAllocator::mem_alloc(sizeof(TCB));
    if (!TCB::kernel)
        return;
    TCB::running = TCB::kernel;
    TCB::idle = TCB::kernel;
    __asm__ volatile("csrw stvec,%0": :"r" (&supervisorTrap));

    kernelMode();

    thread_create(&usermain, &userMainWrapper, nullptr);
    while (!usermain->isFinished())
    {
        thread_dispatch();
    }
    int error = MemoryAllocator::mem_free(usermain);
    if (error == -1)
    {
        printString("Losa dealokacija");
    }
    /*
#include "printing.hpp"
#include "../h/syscall_cpp.hpp"

//static Semaphore* waitForAll;
class B : public Thread {


public:
    B() : Thread() {
    }

    void run() override {
        printString("B\n");
        //waitForAll->signal();
    }
};

class A : public Thread {


public:
    A() : Thread() {
    }
    void run() override {
        printString("A\n");
        //waitForAll->signal();
    }


};


void modFunc() {
    Thread *t[5];
    //
    //static_cast<C*>(t[2])->setThread(t[0],t[1]);


    for (int i = 0; i < 5; i++) {
        t[i] = new A();
        t[i]->start();
    }

    waitForAll = new Semaphore(0);
    for (int i = 0; i < 5; i++) {
        waitForAll->wait();
    }

    for (int i = 0; i < 5; i++) {
        while (!t[i]->isThreadFinished()) {
            Thread::dispatch();
        }
    }

    for (auto thread: t) { delete thread; }
    //delete waitForAll;
}
*/


    //char a=getc();
    // a=a+1;
    //putc(a);
    /*
    void* p1 = MemoryAllocator::mem_alloc(128);
    void* p2 = MemoryAllocator::mem_alloc(64);
    void* p3 = MemoryAllocator::mem_alloc(64);

    //MemoryAllocator::mem_free(p1);
    size_t pom = MemoryAllocator::mem_get_free_space();
    size_t pom1= MemoryAllocator::mem_get_largest_free_block();
    pom=pom1+pom;


    MemoryAllocator::mem_free(p2);
    MemoryAllocator::mem_free(p1);
    MemoryAllocator::mem_free(p3);

    p3 = MemoryAllocator::mem_alloc(64);

    //if ((char*)p3 == (char*)p2)
    */


}
