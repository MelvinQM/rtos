# Practicum deel 1 -Taskscheduling met pthreads.

De opdrachten 1a, 1b en 1d kunt u ook met de online GDB-compiler
https://www.onlinegdb.com/ uitvoeren.

## Opgave 1a
Onderstaand is gegeven de code van 4 pthreads (4 taken). Schrijf
een c-programma dat de 4 taken met de posix-api in round robin
schedult.
Hint:
```c
#include <pthread.h>
pthread_attr_t tattr;
pthread_attr_init(&tattr); //tattr init met defaultwaarden
pthread_attr_setschedpolicy(&tattr, SCHED_RR); //sched policy aanpassen
pthread_create(&tid, &tattr, taskOne, arg);
pthread_create(&tid, &tattr, taskTwo, arg);

void* taskOne()
{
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
    int m,n;
    while(1)
    {
        printf("task 3 \n");
        for (m=0;m<=1000;m++)for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}

void* taskFour()
{
    int m,n;
    while(1)
    {
        printf("task 4 \n");
        for (m=0;m<=1000;m++)
        for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodater een aantal keer een context
        switch naar taak 2 optreedt */
    }
}
```
## Opgave 1b
Onderstaand is gegeven de code van 4 pthreads (4 taken). Thread 1
en thread 2 bevatten een oneindige while-loop en thread 3 en 4
zijn aflopend (geen oneindige while-loop).
Schrijf nu een C-programma dat eerst thread 3 en thread 4 in round
robin uitvoert en na het beeindigen van thread 3 en thread 4 de
uitvoer vervolgt met round robin tussen thread 1 en thread 2. Los
dit probleem op door het gebruik van pthread_join en de 4 taken
een gelijke prioriteit te geven.

```c
void* taskOne()
{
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
    int i,m,n;
    for(i=0;i<40;i++)
    {
        printf("task 3 \n");
        for (m=0;m<=1000;m++) for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodat er een aantal keer een context
        switch naar taak 4 optreedt */
    }
}

void* taskFour()
{
    int i,m,n;
    for(i=0;i<40;i++)
    {
        printf("task 4 \n");
        for (m=0;m<=1000;m++) for(n=0;n<=10000;n++);
        /* De for-lussen dienen om een vertraging te
        realiseren, zodat er een aantal keer een context
        switch naar taak 4 optreedt */
    }
}
```

## Opgave 1C
Gelijk aan opgave 1B, maar los dit probleem nuu op door de juiste
prioriteiten aan de taken te geven en niet dmv pthread_join().
Hint:

```c
#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <sched.h>
#include <time.h>

//run de taken op core nr 0
cpu_set_t mask;
CPU_ZERO(&mask);
CPU_SET(0, &mask);
sched_setaffinity(0, sizeof(mask), &mask);
//tattr init met default values
pthread_attr_init(&tattr1);
pthread_attr_setschedpolicy(&tattr1,SCHED_RR);
pthread_attr_getschedparam(&tattr1,&param1);
param1.sched_priority=150;
pthread_attr_setinheritsched(&tattr1,PTHREAD_EXPLICIT_SCHED);
pthread_attr_setschedparam(&tattr1,&param1);
```

### Opgave 1d
Schrijf een C-programma dat twee periodieke pthreads aanmaakt.
Thread1 heeft een periodetijd van 0,5 sek en thread 2 heeft een
periodetijd van 1,3 sek. Iedere thread drukt per periode de
threadnaam en periodenummer af.
Hint:
Gebruik de code voor een periodieke taak zoals in de theorie is besproken.
```c
//clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline, NULL);
```


# Practicum deel 2 – communicatie tussen pthreads
De opdrachten 2a, 2b en 2c kunt u ook met de online GDB-compiler
https://www.onlinegdb.com/ uitvoeren. Voeg de de compiler-flag -lrt toe.

## Opgave 2a
Schrijf een C-programma dat 2 pthreads aanmaakt en dmv een
(posix)message queue 50 integers overstuurt van thread 1 naar
thread 2.

## Opgave 2b
Schrijf een C-programma dat 2 pthreads aanmaakt en dmv een
(posix)pipe 50 integers overstuurt van thread 1 naar thread 2.

## Opgave 2c
Schrijf een C-programma dat 2 pthreads aanmaakt en dmv shared
memory 50 integers overstuurt van thread 1 naar thread 2.

# Practicum deel 3 – semaforen
De opdrachten 3a en 3b kunt u ook met de online GDB-compiler
https://www.onlinegdb.com/ uitvoeren. Voeg de compiler-flag – lrt toe.

## Opgave 3a
Schrijf een C-programma dat een binaire semafoor en twee threads
aanmaakt (round robin)en met in beide threads een kritieke sectie
behorende bij de binaire semafoor. In kritieke sectie 1 (thread
1) moet 5 keer – telkens om de 1 seconde – de tekst “sectie 1”
worden afgedrukt. In kritieke sectie 2 (thread 2) moet 5 keer –
telkens om de 1 seconde – de tekst “sectie 2” worden afgedrukt.

## Opgave 3b
Gelijk als opgave 3a met nu met een mutex i.p.v. een binaire
semafoor.