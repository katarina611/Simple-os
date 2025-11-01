
#ifndef PROJECT_BASE_V1_1_LIST_HPP
#define PROJECT_BASE_V1_1_LIST_HPP
#include "TCB.hpp"
class List {
public:

    static void push_front(TCB* value);
    static void push_back(TCB* value);
    static TCB* pop_front();
    static TCB* pop_back();
private:
    struct Node
    {
        TCB* tcb;
        Node* next;
    };

    static Node* head;
    static Node* tail;
};

#endif //PROJECT_BASE_V1_HPP