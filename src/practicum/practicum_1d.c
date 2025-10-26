/*
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 1d - Periodic pthreads with different periods.
 * 
 * Assignment:  Schrijf een C-programma dat twee periodieke pthreads aanmaakt.
 *              Thread 1 heeft een periodetijd van 0,5 sek en thread 2 heeft een
 *              periodetijd van 1,3 sek. Iedere thread drukt per periode de
 *              threadnaam en periodenummer af.
 */

#define _POSIX_C_SOURCE 200112L

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

void* taskOne()
{
    printf("Task 1 - Start\n");
    int period = 0;
    struct timespec deadline;
    clock_gettime(CLOCK_MONOTONIC, &deadline);
    while(1)
    {
        printf("Task 1 %d \n", period++);
        deadline.tv_nsec += 500000000; // 0.5 seconds
        if (deadline.tv_nsec >= 1000000000) {
            deadline.tv_nsec -= 1000000000;
            deadline.tv_sec++;
        }
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline, NULL);
    }
}

void* taskTwo()
{
    printf("Task 2 - Start\n");
    int period = 0;
    struct timespec deadline;
    clock_gettime(CLOCK_MONOTONIC, &deadline);
    while(1)
    {
        printf("Task 2 %d \n", period++);
        deadline.tv_nsec += 300000000;  // 0.3 seconds
        deadline.tv_sec += 1;           // 1 second
        if (deadline.tv_nsec >= 1000000000) {
            deadline.tv_nsec -= 1000000000;
            deadline.tv_sec++;
        }
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline, NULL);
    }
}

int main()
{
    pthread_t tid[2];
    pthread_create(&tid[0], NULL, taskOne, NULL);
    pthread_create(&tid[1], NULL, taskTwo, NULL);
    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);
    return 0;
}