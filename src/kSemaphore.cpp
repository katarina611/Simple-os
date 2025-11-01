#include "../h/kSemaphore.hpp"
#include "../h/Scheduler.hpp"
#include "../h/MemoryAllocator.hpp"

kSemaphore* kSemaphore::createkSemaphore(unsigned init)
{
    kSemaphore* sem = (kSemaphore*)MemoryAllocator::mem_alloc(sizeof(kSemaphore));
    if (!sem) return nullptr;
    sem->value = init;
    sem->closed = false;
    sem->tail = nullptr;
    sem->head = nullptr;
    return sem;
}


void kSemaphore::block(TCB* tcb)
{
    Node* node = (Node*)MemoryAllocator::mem_alloc(sizeof(Node));
    node->tcb = tcb;
    node->tcb->setBlocke(true);
    node->next = nullptr;
    if (!tail)
    {
        head = tail = node;
    }
    else
    {
        tail->next = node;
        tail = node;
    }
}

TCB* kSemaphore::unblock()
{
    if (!head) return nullptr;
    Node* node = head;
    head = head->next;
    if (!head) tail = nullptr;
    TCB* tcb = node->tcb;
    tcb->setBlocke(false);
    MemoryAllocator::mem_free(node);
    return tcb;
}

int kSemaphore::wait()
{
    int ret = 0;
    if (closed)
        return -1;

    value--;
    if (value < 0)
    {
        TCB* current = TCB::running;
        block(current);
        TCB::dispatch();

        if (closed)
            return -1;
    }

    return ret;
}

/*int kSemaphore::tryWait()
{
    if (closed) return -1;

    if (value > 0)
    {
        value--;
        return 0;
    }
    else
    {
        return -1;
    }
}*/

int kSemaphore::signal()
{
    if (closed) return -1;

    if (value++ < 0)
    {
        TCB* tcb = unblock();
        if (tcb) Scheduler::put(tcb);
    }
    return 0;
}

int kSemaphore::close()
{
    if (closed) return -1;
    closed = true;

    while (head)
    {
        TCB* tcb = unblock();
        if (tcb) Scheduler::put(tcb);
    }
    return 0;
}
