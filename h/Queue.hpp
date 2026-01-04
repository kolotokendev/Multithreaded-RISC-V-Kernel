#ifndef OS1_QUEUE_HPP
#define OS1_QUEUE_HPP

#include "MemoryAllocator.hpp"
#include "TCB.hpp"

class Queue {
public:
    Queue();

    void insert(TCB* tcb);
    TCB* remove();

    TCB* timeFirst() { return headTime; }

    void insertSem(TCB* tcb);
    TCB* removeSem();

    void insertSleep(TCB* tcb);
    TCB* removeSleep();

private:
    TCB* head;
    TCB* tail;
    TCB* headTime;
};

#endif