/*
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 3b - Mutex with two pthreads.
 * 
 * Assignment: Gelijk als opgave 3a met nu met een mutex i.p.v. een binaire semafoor. 
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int available = 0;
pthread_mutex_t lock;
pthread_cond_t cond;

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
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&lock);
        
        while (available == 1) pthread_cond_wait(&cond, &lock);
        
        printf("sectie 1\n");
        sleep(1);
        
        // Wake up section 2
        available = 1;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }
}

void* taskTwo()
{
    printSchedulerInfo("Task 2 - Start");
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&lock);
        
        while (available == 0) pthread_cond_wait(&cond, &lock);
        
        printf("sectie 2\n");
        sleep(1);

        // Wake up section 1
        available = 0;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }
}


int main() {
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    // Declare thread identifiers
    pthread_t thread1, thread2;
    struct sched_param param;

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
    pthread_attr_destroy(&tattr);
    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}
