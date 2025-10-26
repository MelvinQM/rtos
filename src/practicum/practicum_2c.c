/*
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 2c - Shared Memory between two pthreads.
 * 
 * Assignment:  Schrijf een C-programma dat 2 pthreads aanmaakt en dmv shared
 *              memory 50 integers overstuurt van thread 1 naar thread 2.
 * 
 * Source: https://www.geeksforgeeks.org/linux-unix/mutex-lock-for-linux-thread-synchronization/
 */

#include <stdio.h>
#include <pthread.h>
#include <mqueue.h>
#include <unistd.h>

#define NUM_MESSAGES 50

int sharedValue = 0;
int available = 0; // Boolean
pthread_mutex_t lock;
pthread_cond_t cond;


void* taskOne()
{
    printf("Task 1 - Start (Sender)\n");
    for(int i = 1; i <= NUM_MESSAGES; i++)
    {
        pthread_mutex_lock(&lock);
        printf("Sending: %d\n", i);

        while (available == 1)
            pthread_cond_wait(&cond, &lock);

        sharedValue = i;
        available = 1;

        // Wake up receiver
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
        usleep(100000); // For better readability of output
    }

    // Send -1 to indicate end of transmission
    pthread_mutex_lock(&lock);
    while (available == 1)
        pthread_cond_wait(&cond, &lock);
    sharedValue = -1; // indicates end
    available = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&lock);

}

void* taskTwo()
{
    
    printf("Task 2 - Start (Receiver)\n");
    int value;
    while(1)
    {
        pthread_mutex_lock(&lock);
        
        while (available == 0)
            pthread_cond_wait(&cond, &lock);

        // When sharedValue is -1, end the loop
        if (sharedValue == -1) {
            pthread_mutex_unlock(&lock);
            break;
        }

        printf("Received: %d\n", sharedValue);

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

    
    // Create threads and wait for them to finish
    pthread_create(&thread1, NULL, taskOne, NULL);
    pthread_create(&thread2, NULL, taskTwo, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Cleanup
    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}