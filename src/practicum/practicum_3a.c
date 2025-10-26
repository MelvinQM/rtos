/*
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 3a - Binary Semaphore with two pthreads.
 * 
 * Assignment:  Schrijf een C-programma dat een binaire semafoor en twee threads
 *              aanmaakt (round robin) en met in beide threads een kritieke sectie
 *              behorende bij de binaire semafoor. In kritieke sectie 1 (thread 1) 
 *              moet 5 keer – telkens om de 1 seconde – de tekst “sectie 1”
 *              worden afgedrukt. In kritieke sectie 2 (thread 2) moet 5 keer –
 *              telkens om de 1 seconde – de tekst “sectie 2” worden afgedrukt.
 * 
 * Notes: Using 2 semaphores to ensure a thread doesn't reenter the critical section before the other thread can enter.
 */

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t binarySemaphoreOne, binarySemaphoreTwo; // Binaire semafoor
#define MESSAGE_COUNT 5

void printSchedulerInfo(const char* name) {
    int policy;
    struct sched_param param;

    if (pthread_getschedparam(pthread_self(), &policy, &param) == 0) {
        printf("[%s] policy = %s, priority = %d\n",
               name,
               (policy == SCHED_OTHER ? "SCHED_OTHER" :
                policy == SCHED_FIFO  ? "SCHED_FIFO"  :
                policy == SCHED_RR    ? "SCHED_RR"    : "UNKNOWN"),
               param.sched_priority);
    } else {
        perror("pthread_getschedparam");
    }
}

void* taskOne()
{
    printSchedulerInfo("Task 1 - Start");
    for (int i = 0; i < MESSAGE_COUNT; i++) {
        sem_wait(&binarySemaphoreOne);
        printf("sectie 1\n");
        sleep(1);
        sem_post(&binarySemaphoreTwo);
    }
}

void* taskTwo()
{
    printSchedulerInfo("Task 2 - Start");
    int value;
    for (int i = 0; i < MESSAGE_COUNT; i++) {
        sem_wait(&binarySemaphoreTwo);
        printf("sectie 2\n");
        sleep(1);
        sem_post(&binarySemaphoreOne);
    }
}


int main() {
    // Declare thread identifiers
    pthread_t thread1, thread2;
    struct sched_param param;

    // Initialize binary semaphore
    sem_init(&binarySemaphoreOne, 0, 1);
    sem_init(&binarySemaphoreTwo, 0, 0);    
    
    // Set thread attributes
    pthread_attr_t tattr;
    pthread_attr_init(&tattr);
    pthread_attr_setschedpolicy(&tattr, SCHED_RR);
    pthread_attr_setinheritsched(&tattr, PTHREAD_EXPLICIT_SCHED);
    param.sched_priority = 10;
    pthread_attr_setschedparam(&tattr, &param);

    // Create threads and wait for them to finish
    pthread_create(&thread1, &tattr, taskOne, NULL);
    pthread_create(&thread2, &tattr, taskTwo, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Cleanup
    sem_destroy(&binarySemaphoreOne);
    sem_destroy(&binarySemaphoreTwo);
    pthread_attr_destroy(&tattr);

    return 0;
}
