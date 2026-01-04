#ifndef OS1_MYSEMAPHORE_HPP
#define OS1_MYSEMAPHORE_HPP

#include "TCB.hpp"
#include "Queue.hpp"

class MySemaphore {
public:
    MySemaphore(int init = 0);

    static void semaphoreTimerUpdate();
    int value() const{ return val; }

    enum SemaphoreConstants{
        SEMDEAD = -1UL,
        TIMEOUT = -2UL
    };

    uint64 wait();
    uint64 timedWait(time_t timeout);
    //uint64 timedWait();
    uint64 tryWait();
    void signal();

    void* operator new(size_t size);
    void operator delete(void *addr) noexcept;
    //void* operator new[](size_t size);
    //void operator delete[](void *addr) noexcept;

    ~MySemaphore();

    static void _sem_open();
    static void _sem_close();
    static void _sem_wait();
    static void _sem_signal();
    static void _sem_timedwait();
    static void _sem_trywait();

private:
    void block();
    void unblock();
    void timeBlock();

    int val;
    Queue blocked;

    static MySemaphore* head;
    static MySemaphore* tail;

    MySemaphore* next = nullptr; // used in timedwait for timer update
};

#endif