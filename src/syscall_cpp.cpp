//
// Created by os on 8/19/25.
//
#include "../h/syscall_cpp.hpp"

void* operator new(size_t size)
{
    return mem_alloc(size);
}

void operator delete(void* ptr)
{
    mem_free(ptr);
}


Thread::Thread() : body(nullptr), arg(nullptr), myHandle(nullptr)
{

}

Thread::~Thread()
{
}

int Thread::start()
{
    if (!body) {
        body = [](void* arg) {
            ((Thread*)arg)->run();
        };
        arg = this;
    }
     return thread_create(&myHandle, body, arg);

}

int Thread::sleep(time_t time)
{
    return -2;
}

void Thread::dispatch()
{
    thread_dispatch();
}


Semaphore::Semaphore(unsigned init)
{
    sem_open(&myHandle,(int) init);
}

Semaphore::~Semaphore()
{
    sem_close(myHandle);
}

int Semaphore::wait()
{
    return sem_wait(myHandle);
}

int Semaphore::signal()
{
    return sem_signal(myHandle);
}


char Console::getc() { return ::getc(); }
void Console::putc(char c) { ::putc(c); }