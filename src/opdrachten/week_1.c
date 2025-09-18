#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main() {
    struct timespec start, end;

    clock_gettime(CLOCK_REALTIME, &start);
    sleep(2);
    clock_gettime(CLOCK_REALTIME, &end);


    printf("Seconds since: %ld\n",  end.tv_sec - start.tv_sec);
    printf("Nano Seconds (Remainder): %ld\n",  end.tv_nsec - start.tv_nsec);

    return 0;
}