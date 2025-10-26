/*
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 2a - POSIX Message Queue between two pthreads.
 * 
 * Assignment:  Schrijf een C-programma dat 2 pthreads aanmaakt en dmv een 
 *              (posix)message queue 50 integers overstuurt van thread 1 naar thread 2.
 */

#include <stdio.h>
#include <pthread.h>
#include <mqueue.h>
#include <unistd.h>

#define QUEUE_NAME   "/my_queue"
#define NUM_MESSAGES 50
mqd_t mq;

void* taskOne()
{
    printf("Task 1 - Start (Sender)\n");
    for(int i = 1; i <= NUM_MESSAGES; i++)
    {
        printf("Sending: %d\n", i);
        mq_send(mq, (char*)&i, sizeof(int), 0);
        usleep(100000); // For better readability of output
    }

    // Send -1 to indicate end of transmission
    int end = -1;
    mq_send(mq, (char*)&end, sizeof(int), 0);
}

void* taskTwo()
{
    printf("Task 2 - Start (Receiver)\n");
    int value;
    while(1)
    {
        // Receive message from queue (Blocking)
        mq_receive(mq, (char*)&value, sizeof(int), NULL);

        // Check for end of transmission
        if (value == -1)
            break;

        printf("Received: %d\n", value);
    }
}


int main() {
    // Declare thread identifiers
    pthread_t thread1, thread2;

    // Define message queue attributes
    struct mq_attr attr = {
        .mq_flags = 0,
        .mq_maxmsg = 10,
        .mq_msgsize = sizeof(int),
        .mq_curmsgs = 0
    };

    // Create the message queue
    mq = mq_open(QUEUE_NAME, O_CREAT | O_RDWR, 0644, &attr);
    
    // Create threads and wait for them to finish
    pthread_create(&thread1, NULL, taskOne, NULL);
    pthread_create(&thread2, NULL, taskTwo, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Cleanup
    mq_close(mq);
    mq_unlink(QUEUE_NAME);

    return 0;
}