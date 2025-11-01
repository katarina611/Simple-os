#include "../h/List.hpp"

List::Node* List::head = nullptr;
List::Node* List::tail = nullptr;

void List::push_front(TCB* tcb) {
    Node* newNode = (Node*)MemoryAllocator::mem_alloc(sizeof(Node));
    if(!head){
        head = tail = newNode;
    }
    else {
        head->next = newNode;
        head = newNode;
    }

}

void List::push_back(TCB* tcb) {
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

TCB* List::pop_front() {
    if (!head) return nullptr;
    Node* node = head;
    TCB* tcb = node->tcb;
    head = head->next;
    if (!head) tail = nullptr;
    MemoryAllocator::mem_free(node);
    return tcb;
}

TCB* List::pop_back() {
    if (!head) return nullptr;

    if (head == tail) {
        Node* node = head;
        TCB* tcb = node->tcb;
        head = tail = nullptr;
        MemoryAllocator::mem_free(node);
        return tcb;
    }

    Node* prev = nullptr;
    Node* cur  = head;
    while (cur->next) {
        prev = cur;
        cur  = cur->next;
    }
    TCB* tcb = cur->tcb;
    prev->next = nullptr;
    tail = prev;
    MemoryAllocator::mem_free(cur);
    return tcb;
}
