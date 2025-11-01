//
// Created by os on 8/18/25.
//
#include "../h/TCB.hpp"
#include "../h/Scheduler.hpp"
#include "../h/codes.hpp"
#include "../test/printing.hpp"
TCB* TCB::running = nullptr;
TCB* TCB::kernel = nullptr;
TCB* TCB::idle = nullptr;


void TCB::threadWrapper()
{
    TCB* self = running;
    self->body(self->args);
    thread_exit();
}


TCB::TCB()
{
    body = nullptr;
    args = nullptr;
    stack = nullptr;
    finished = false;
    blocked = false;
    context = {0, 0};
}

TCB::~TCB()
{
    MemoryAllocator::mem_free(running->stack);
}

TCB* TCB::createThread(Body body, void* arg, uint64* stack)
{
    TCB* t = (TCB*)MemoryAllocator::mem_alloc(sizeof(TCB));
    if (!t)
        return nullptr;
    t->body = body;
    t->args = arg;
    t->stack = stack;
    t->finished = false;
    t->blocked = false;

    t->context.sp = (uint64)(stack + DEFAULT_STACK_SIZE);
    t->context.ra = (uint64)&TCB::threadWrapper;
    return t;
}

void TCB::yield()
{
    pushRegisters();
    TCB::dispatch();
    popRegisters();
}

void TCB::dispatch()
{
    TCB* old = running;
    running = Scheduler::get();
    if (!running)
        running = idle;
    if (!old->finished && !old->blocked)
    {
        Scheduler::put(old);
    }
    contextSwitch(&old->context, &running->context);
}
