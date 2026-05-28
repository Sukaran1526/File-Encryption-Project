#define _XOPEN_SOURCE 500

#include <unistd.h>     // 💡 Moved to line 1! For fork() and ftruncate()
#include <sys/mman.h>   // 💡 Moved up! For shm_open and mmap
#include <sys/stat.h>   // 💡 Moved up! For mode constants
#include <fcntl.h>      // 💡 Moved up! For O_CREAT and O_RDWR
#include <atomic>
#include <cstring>
#include <iostream>
#include<semaphore.h>
#include<thread>

// Now include your project files safely
#include "ProcessManagement.hpp"
#include "../encrptdecrypt/Cryption.hpp"


ProcessManagement::ProcessManagement() {
    sem_t* itemSemaphore=sem_open("/item_semaphore", O_CREAT, 0666, 0);

    sem_t* emptySemaphore=sem_open("/empty_semaphore", O_CREAT, 0666, 100);

    
    shmFd=shm_open("/my_queue", O_CREAT | O_RDWR, 0666);
    ftruncate(shmFd, sizeof(SharedMemory));
    sharedMem=static_cast<SharedMemory*>(mmap(0, sizeof(SharedMemory), PROT_READ | PROT_WRITE, MAP_SHARED, shmFd, 0));
    
    sharedMem->front=0; 
    sharedMem->rear=0;
    sharedMem->size.store(0);

}

bool ProcessManagement::submitToQueue(std::unique_ptr<Task> task) {
    sem_wait(emptySemaphore); 
    std::unique_lock<std::mutex> lock(queuelock);
    if (sharedMem->size.load() >=100) {
        return false;
    }

    strcpy(sharedMem->tasks[sharedMem->rear], task->toString().c_str());
    sharedMem->rear = (sharedMem->rear + 1) % 100;
    sharedMem->size.fetch_add(1);
    lock.unlock();
    sem_post(itemSemaphore);

    // int pid=fork();
    //     if(pid<0){
    //         return false;
    //     }
    //     else if(pid>0){
    //         std::cout<<"Entering parent process"<<std::endl;
    //     }
    //     else{
    //         std::cout<<"Entering child process"<<std::endl;
    //         executeTasks();
    //         std::cout<<"Exiting child process"<<std::endl;
    //         exit(0);
    //     }
    //     return true;

    std::thread thread_1(&ProcessManagement::executeTasks, this)  ;
    thread_1.detach();
    return false;
}

void ProcessManagement::executeTasks() {
        sem_wait(itemSemaphore);
        std::unique_lock<std::mutex> lock(queuelock);
        char taskstr[256];
        strcpy(taskstr, sharedMem->tasks[sharedMem->front]);
        sharedMem->front = (sharedMem->front + 1) % 100;
        sharedMem->size.fetch_sub(1);
        lock.unlock();
        sem_post(emptySemaphore);

        std::cout<<"Executing multithreaded task: "<<taskstr<<std::endl;
        executeCryption(taskstr);
        
    
}


ProcessManagement::~ProcessManagement() {
    munmap(sharedMem, sizeof(SharedMemory));
    close(shmFd);
    shm_unlink("/my_queue");
}
