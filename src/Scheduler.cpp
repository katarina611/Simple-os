//
// Created by os on 8/18/25.
//
#include "../h/Scheduler.hpp"

Scheduler::Node* Scheduler::head = nullptr;
Scheduler::Node* Scheduler::tail = nullptr;

void Scheduler::put(TCB* tcb) {
    Node* newNode =(Node*) MemoryAllocator::mem_alloc(sizeof(Node));
    newNode->tcb=tcb;
    newNode->next=nullptr;
    if (!tail) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

TCB* Scheduler::get() {
    if (!head) return nullptr;
    Node* node = head;
    TCB* tcb = node->tcb;
    head = head->next;
    if (!head) tail = nullptr;
    MemoryAllocator::mem_free(node);
    return tcb;
}
