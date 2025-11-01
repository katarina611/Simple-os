//
// Created by os on 8/19/25.
//

#ifndef PROJECT_BASE_V1_1_SCHEMAPORE_HPP
#define PROJECT_BASE_V1_1_SCHEMAPORE_HPP
#include "TCB.hpp"

class kSemaphore
{
public:
    static kSemaphore* createkSemaphore(unsigned init = 1);
    int wait();
    /*int tryWait();*/
    int close();
    int signal();

private:
    volatile bool closed;
    volatile int value;

    struct Node
    {
        TCB* tcb;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;

    void block(TCB* tcb);
    TCB* unblock();
};

#endif //PROJECT_BASE_V1_1_SCHEMAPORE_HPP
