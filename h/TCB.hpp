//
// Created by os on 8/18/25.
//

#ifndef PROJECT_BASE_V1_1_TCB_HPP
#define PROJECT_BASE_V1_1_TCB_HPP
#include "../lib/hw.h"
#include "../h/MemoryAllocator.hpp"

extern const size_t DEFAULT_STACK_SIZE;

class TCB
{
public:
    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    using Body = void (*)(void*);

    void setFinished(bool value) { finished = value; }
    bool isFinished() const { return finished; }
    void setBlocke(bool value){blocked=value;}
    bool isBlocked() const { return blocked; }
    static TCB* createThread(Body body, void* arg = nullptr, uint64* stack = nullptr);
    static void exit();
    static void init();
    static void threadWrapper();

    static void yield();
    static void dispatch();
    static TCB* running;
    static TCB* kernel;
    static TCB* idle;

private:
    TCB();
    ~TCB();
    Body body;
    uint64* stack;
    void* args;
    Context context;
    bool finished;
    bool blocked;
};

extern "C" {
void pushRegisters();
void popRegisters();
void contextSwitch(TCB::Context* oldContext, TCB::Context* newContext);
}
#endif //PROJECT_BASE_V1_1_TCB_HPP
