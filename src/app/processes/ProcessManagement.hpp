#ifndef PROCESS_MANAGEMENT_HPP
#define PROCESS_MANAGEMENT_HPP
#include "Task.hpp"
#include<queue>
#include<memory>
#include <atomic>
#include<semaphore.h>
#include <mutex>

class ProcessManagement {

    sem_t* itemSemaphore;
    sem_t* emptySemaphore;

    public:
        ProcessManagement();
        ~ProcessManagement();
        bool submitToQueue(std::unique_ptr<Task> task);
        void executeTasks();
    private:
        struct SharedMemory{
            std::atomic<int> size;
            char tasks[100][256];
            int front;
            int rear;

            void printSharedMemory(){
                std::cout<<"Size: "<<size<<std::endl;
                std::cout<<"Front: "<<front<<std::endl;
                std::cout<<"Rear: "<<rear<<std::endl;
                for(int i=0;i<size;i++){
                    std::cout<<"Task "<<i+1<<": "<<tasks[i]<<std::endl;
                }
            }
        };

        SharedMemory * sharedMem;
        int shmFd;
        const char * shmName= "/my_queue";
        std::mutex queuelock;
        
        
};


#endif