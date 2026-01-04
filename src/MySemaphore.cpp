#include "../h/Riscv.hpp"
#include "../h/Scheduler.hpp"
#include "../h/MySemaphore.hpp"

MySemaphore* MySemaphore::head = nullptr;
MySemaphore* MySemaphore::tail = nullptr;

void MySemaphore::semaphoreTimerUpdate() {
    MySemaphore* curr = head;
    while(curr){
        while(curr->blocked.timeFirst() && Riscv::getCurrentTime() >= curr->blocked.timeFirst()->getWaitTime()) {
            curr->blocked.timeFirst()->setSemTimeout(true);
            curr->val++;
            Scheduler::put(curr->blocked.removeSem());
        }
        curr = curr->next;
    }
}

MySemaphore::~MySemaphore() {
    TCB* tcb;
    while ((tcb = blocked.remove())) {
        tcb->setClosedSemaphore(true);
        Scheduler::put(tcb);
    }
}

uint64 MySemaphore::wait() {
    if (--val < 0) block();
    if(TCB::running->getClosedSemaphore()) return -1;
    else return 0;
}

void MySemaphore::block() {
    TCB::running->setRunnable(false);
    blocked.insert(TCB::running);
    TCB::_thread_dispatch();
}

void MySemaphore::timeBlock(){
    TCB::running->setRunnable(false);
    blocked.insertSem(TCB::running);
    TCB::_thread_dispatch();
}

void MySemaphore::unblock() {
    TCB* tcb = blocked.remove();
    if (tcb) {
        tcb->setClosedSemaphore(false);
        Scheduler::put(tcb);
    }
}

uint64 MySemaphore::timedWait(time_t timeout) {
    TCB::running->setWaitTime(timeout + Riscv::getCurrentTime());
    if(--val) timeBlock();
    TCB::running->setWaitTime(0);
    if(TCB::running->getClosedSemaphore()){
        TCB::running->setClosedSemaphore(false);
        return SEMDEAD;
    }
    if(TCB::running->getSemTimeout()){
        TCB::running->setSemTimeout(false);
        return TIMEOUT;
    }
    return 0;
}

uint64 MySemaphore::tryWait() {
    int testVal = val - 1;
    if(testVal == 0){
        wait();
        return 0;
    }
    if(testVal > 0){
        wait();
        return 1;
    }
    return -1;
}

void MySemaphore::signal() {
    if (++val <= 0) unblock();
}

void* MySemaphore::operator new(size_t size) {
    return MemoryAllocator::mem_alloc(size);
}
void MySemaphore::operator delete(void* addr) noexcept{
    MemoryAllocator::mem_free(addr);
}
/*void* MySemaphore::operator new[](size_t size) {
    return MemoryAllocator::mem_alloc(size);
}
void MySemaphore::operator delete[](void* addr) noexcept{
    MemoryAllocator::mem_free(addr);
}*/


// ----- SYSTEM CALLS -----

void MySemaphore::_sem_open() {
    MySemaphore** handle = (MySemaphore**) Riscv::r_a_index_stack(1);
    uint64 val = Riscv::r_a_index_stack(2);
    (*handle) = new MySemaphore((int)val);

    if(!(*handle)){ // memory allocation failed
        Riscv::w_a0_stack(-1);
        return;
    }

    if(!head) head = (*handle);
    else tail->next = (*handle);
    tail = (*handle);

    Riscv::w_a0_stack(0);
}

void MySemaphore::_sem_close() {
    MySemaphore* handle = (MySemaphore*) Riscv::r_a_index_stack(1);
    if(!handle){
        Riscv::w_a0_stack(0);
        return;
    }
    MySemaphore* curr = head, *prev = nullptr;
    while(curr && curr != handle){
        prev = curr;
        curr = curr->next;
    }
    if(curr){
        if(!prev) head = curr->next;
        else prev->next = curr->next;
        if(!curr->next) tail = prev;
    }
    delete handle;
    Riscv::w_a0_stack(0);
}

void MySemaphore::_sem_wait() {
    MySemaphore* handle = (MySemaphore*) Riscv::r_a_index_stack(1);
    if(!handle){
        Riscv::w_a0_stack(-1);
        return;
    }
    uint64 ret = handle->wait();
    Riscv::w_a0_stack(ret);
}

void MySemaphore::_sem_signal() {
    MySemaphore* handle = (MySemaphore*) Riscv::r_a_index_stack(1);
    if (!handle) {
        Riscv::w_a0_stack(-1);
        return;
    }
    handle->signal();
    Riscv::w_a0_stack(0);
}

void MySemaphore::_sem_timedwait(){
    MySemaphore* handle = (MySemaphore*) Riscv::r_a_index_stack(1);
    time_t timeout = (time_t) Riscv::r_a_index_stack(2);
    if(!handle){
        Riscv::w_a0_stack(-3);
        return;
    }
    uint64 ret = handle->timedWait(timeout);
    Riscv::w_a0_stack(ret);
}

void MySemaphore::_sem_trywait(){
    MySemaphore* handle = (MySemaphore*) Riscv::r_a_index_stack(1);
    if(!handle){
        Riscv::w_a0_stack(-2);
        return;
    }
    uint64 ret = handle->tryWait();
    Riscv::w_a0_stack(ret);
}

MySemaphore::MySemaphore(int init) {
    val = init;
}
