/*
 * Author: Melvin Moes
 * Date: 26-10-2025
 * Description: Practicum 2b - POSIX Pipe between two pthreads.
 * 
 * Assignment:  Schrijf een C-programma dat 2 pthreads aanmaakt en dmv een 
 *              (posix)pipe 50 integers overstuurt van thread 1 naar thread 2.
 * 
 * Differences between pipe and message queue:
        1.  Pipes are unidirectional, meaning data flows in one direction (from write end to read end). 
            Message queues are bidirectional, allowing messages to be sent and received in both directions.
        2.  Pipes have no message boundaries; data is treated as a continuous stream. 
            Since we only send integers, this is manageable by always reading sizeof(int) bytes.
 */

#include <stdio.h>
#include <pthread.h>
#include <mqueue.h>
#include <unistd.h>

#define NUM_MESSAGES 50

int pipefd[2]; // [0] = read end, [1] = write end

void* taskOne()
{
    printf("Task 1 - Start (Sender)\n");
    for(int i = 1; i <= NUM_MESSAGES; i++)
    {
        printf("Sending: %d\n", i);
        write(pipefd[1], &i, sizeof(int));
        usleep(100000); // For better readability of output
    }
    // Send -1 to indicate end of transmission
    int end = -1;
    write(pipefd[1], &end, sizeof(int));
    close(pipefd[1]);
}

void* taskTwo()
{
    printf("Task 2 - Start (Receiver)\n");
    int value;
    while(1)
    {
        read(pipefd[0], &value, sizeof(int));
        
        // Check for end of transmission
        if(value == -1)
            break;

        printf("Received: %d\n", value);
    }
    close(pipefd[0]);
}


int main() {
    // Declare thread identifiers
    pthread_t thread1, thread2;

    // Define posix pipe 
    pipe(pipefd);
    
    // Create threads and wait for them to finish
    pthread_create(&thread1, NULL, taskOne, NULL);
    pthread_create(&thread2, NULL, taskTwo, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}