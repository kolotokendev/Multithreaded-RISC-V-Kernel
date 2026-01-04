# Multithreaded-RISC-V-Kernel
This project is a preemptive, multithreaded operating system kernel developed for the RISC-V architecture. It provides core OS functionalities including thread management, synchronization primitives, and memory allocation, designed to run on a RISC-V virtual machine.

# Features
This project is a preemptive, multithreaded operating system kernel developed for the RISC-V architecture. It provides core OS functionalities including thread management, synchronization primitives, and memory allocation, designed to run on a RISC-V virtual machine.

- Preemptive Multithreading: Implements a time-sharing scheduler that manages thread context switching using RISC-V assembly.

- System Call Interface: A 3-layer architecture (User API, System API, and Kernel implementation) providing a secure transition between user and supervisor modes via the ecall instruction.

- Memory Management: Features an efficient first-fit memory allocator for dynamic kernel and user space partitioning.

- Synchronization Primitives: Implementation of semaphores, including time-based semaphores (wait with timeout) to prevent indefinite blocking.

- Console I/O: Interrupt-driven character input and output handling for asynchronous communication.

# System Architecture
The kernel operates in Supervisor Mode, while user applications run in User Mode to ensure system stability and security. All hardware-related interactions, such as timer interrupts and external device interrupts, are handled through a central interrupt routine.

# Core Components
Thread Scheduler: Manages the Ready queue and handles time-slice expiration.
Semaphore Logic: Manages blocked threads and handles synchronization between concurrent processes
Kernel Entry/Exit: Assembly-level wrappers that save and restore processor registers during context switches or system calls

Developed as the final project for the Operating Systems course at the School of Electrical Engineering, University of Belgrade.
$
