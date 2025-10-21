// Onderstaand is gegeven de code van 4 pthreads (4 taken). Thread 1 en thread 2 bevatten een oneindige while-loop en thread 3 en 4 zijn aflopend (geen oneindige while-loop).
// Schrijf nu een C-programma dat eerst thread 3 en thread 4 in round robin uitvoert en na het beeindigen van thread 3 en thread 4 de
// uitvoer vervolgt met round robin tussen thread 1 en thread 2. Los dit probleem op door het gebruik van pthread_join en de 4 taken een gelijke prioriteit te geven.

#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <sched.h>
#include <time.h>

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
    int m,n;
    while(1)
    {
        printf("task 1 \n");
        for (m=0;m<=1000;m++)for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}

void* taskTwo()
{
    printSchedulerInfo("Task 2 - Start");
    int m,n;
    while(1)
    {
        printf("task 2 \n");
        for (m=0;m<=1000;m++)for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}

void* taskThree()
{
    printSchedulerInfo("Task 3 - Start");
    int i,m,n;
    for(i=0;i<40;i++)
    {
        printf("task 3 \n");
        for (m=0;m<=1000;m++) for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodat er een aantal keer een context
        switch naar taak 4 optreedt */
    }
    printf("Task 3 - End\n");
}

void* taskFour()
{
    printSchedulerInfo("Task 4 - Start");
    int i,m,n;
    for(i=0;i<40;i++)
    {
        printf("task 4 \n");
        for (m=0;m<=1000;m++) for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodat er een aantal keer een context
        switch naar taak 4 optreedt */
    }
    printf("Task 4 - End\n");
}

int main()
{
    cpu_set_t mask;
    CPU_ZERO(&mask);
    CPU_SET(0, &mask);
    sched_setaffinity(0, sizeof(mask), &mask);

    pthread_attr_t tattr;
    pthread_t tid[4];
    struct sched_param param;

    pthread_attr_init(&tattr);
    pthread_attr_setschedpolicy(&tattr, SCHED_RR);
    pthread_attr_setinheritsched(&tattr, PTHREAD_EXPLICIT_SCHED);
    
    // Task 1
    param.sched_priority = 10;
    pthread_attr_setschedparam(&tattr, &param);
    pthread_create(&tid[0], &tattr, taskOne, NULL);
    // Task 2
    pthread_attr_setschedparam(&tattr, &param);
    pthread_create(&tid[1], &tattr, taskTwo, NULL);
    // Task 3
    param.sched_priority = 50;
    pthread_attr_setschedparam(&tattr, &param);
    pthread_create(&tid[2], &tattr, taskThree, NULL);
    // Task 4
    pthread_attr_setschedparam(&tattr, &param);
    pthread_create(&tid[3], &tattr, taskFour, NULL);
    
    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);
    pthread_join(tid[2], NULL);
    pthread_join(tid[3], NULL);

    // Cleanup
    pthread_attr_destroy(&tattr);

    return 0;
}