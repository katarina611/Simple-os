//
// Created by os on 8/18/25.
//

#ifndef PROJECT_BASE_V1_1_SCHEDULER_HPP
#define PROJECT_BASE_V1_1_SCHEDULER_HPP

#include "TCB.hpp"

class Scheduler
{
public:
    static void put(TCB* tcb);
    static TCB* get();

private:
    struct Node
    {
        TCB* tcb;
        Node* next;
    };

    static Node* head;
    static Node* tail;
};

#endif //PROJECT_BASE_V1_1_SCHEDULER_HPP
