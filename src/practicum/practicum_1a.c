/**
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 1a - Round Robin Scheduling with POSIX threads
 * 
 * Assignment:  Schrijf een c-programma dat de 4 taken met de posix-api in round robin schedult.
 */


#include <pthread.h>
#include <stdio.h>

// Function print out scheduling policy and priority of the thread. To verify if round robin is being used.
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
    printSchedulerInfo("task 1 - start");
    int m,n;
    while(1)
    {
        printf("task 1 \n");
        for (m=0;m<=1000;m++)for(n=0;n<=10000;n++);
        printf("task 1 - after \n");
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}

void* taskTwo()
{
    printSchedulerInfo("task 2 - start");
    int m,n;
    while(1)
    {
        printf("task 2 \n");
        for (m=0;m<=1000;m++)for(n=0;n<=10000;n++);
        printf("task 2 - after \n");

            /* De for-lussen dienen om een vertraging te
            realiseren, zodater een aantal keer een context
            switch naar taak 2 optreedt */
    }
}

void* taskThree()
{
    printSchedulerInfo("task 3 - start");
    int m,n;
    while(1)
    {
        printf("task 3 \n");
        for (m=0;m<=1000;m++)for(n=0;n<=10000;n++);
        printf("task 3 - after \n");
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}

void* taskFour()
{
    printSchedulerInfo("task 4 - start");
    int m,n;
    while(1)
    {
        printf("task 4 \n");
        for (m=0;m<=1000;m++)
        for(n=0;n<=10000;n++);
        printf("task 4 - after \n");
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}

int main()
{
    pthread_attr_t tattr;
    pthread_t tid[4];
    struct sched_param param;

    pthread_attr_init(&tattr);
    pthread_attr_setschedpolicy(&tattr, SCHED_RR);
    pthread_attr_setinheritsched(&tattr, PTHREAD_EXPLICIT_SCHED);
    param.sched_priority = 10;
    pthread_attr_setschedparam(&tattr, &param);

    pthread_create(&tid[0], &tattr, taskOne, NULL);     // Task 1
    pthread_create(&tid[1], &tattr, taskTwo, NULL);     // Task 2
    pthread_create(&tid[2], &tattr, taskThree, NULL);   // Task 3
    pthread_create(&tid[3], &tattr, taskFour, NULL);    // Task 4

    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);
    pthread_join(tid[2], NULL);
    pthread_join(tid[3], NULL);

    // Cleanup
    pthread_attr_destroy(&tattr);

    return 0;
}
