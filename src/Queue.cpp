#include "../h/Queue.hpp"

Queue::Queue() {
    head = nullptr;
    tail = nullptr;
    headTime = nullptr;
}

void Queue::insert(TCB *tcb) {
    tcb->next = nullptr;
    if (!head) head = tcb;
    else tail->next = tcb;
    tail = tcb;
}

TCB *Queue::remove() {
    if (!head) return nullptr;
    TCB* ret = head;

    if(headTime){
        TCB* curr = headTime, *prev = nullptr;
        while(curr && curr != ret){
            prev = curr;
            curr = curr->nextTime;
        }
        if(!prev) headTime = curr->nextTime;
        else prev->nextTime = curr->nextTime;
    }

    head = head->next;
    if (!head) tail = nullptr;
    ret->next = nullptr;
    ret->nextTime = nullptr;
    return ret;
}

void Queue::insertSem(TCB *tcb) {
    this->insert(tcb);
    TCB* prev = nullptr;
    TCB* curr = headTime;
    while (curr && tcb->getWaitTime() > curr->getWaitTime()) {
        prev = curr;
        curr = curr->nextTime;
    }
    tcb->nextTime = curr;
    if (!prev) headTime = tcb;
    else prev->nextTime = tcb;
}

TCB *Queue::removeSem() {
    if (!headTime) return nullptr;
    if (!head) return nullptr;
    TCB* ret = headTime;

    TCB* curr = head, *prev = nullptr;
    while(curr && curr != ret){
        prev = curr;
        curr = curr->next;
    }

    if(!prev) head = curr->next;
    else prev->next = curr->next;
    if(!curr->next) tail = prev;

    headTime = headTime->nextTime;
    ret->next = nullptr;
    ret->nextTime = nullptr;
    return ret;
}

void Queue::insertSleep(TCB *tcb) {
    TCB* prev = nullptr;
    TCB* curr = headTime;
    while (curr && tcb->getSleepTime() > curr->getSleepTime()) {
        prev = curr;
        curr = curr->nextTime;
    }
    tcb->nextTime = curr;
    if (!prev) headTime = tcb;
    else prev->nextTime = tcb;
}

TCB *Queue::removeSleep() {
    if(!headTime) return nullptr;
    TCB* ret = headTime;
    headTime = headTime->nextTime;
    ret->next = nullptr;
    ret->nextTime = nullptr;
    return ret;
}

