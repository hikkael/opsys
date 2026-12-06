
/*
 counter++ is not atomic function . it is actually counter = counter +1 which is
 three separate CPU instructions: load from memory, increment in a register, and store back. 
 In (A), multiple threads can read the same old value simultaneously and overwrite each other's
 updates, causing lost increments in a race condition . When a context switch happens 
 (or another core executes concurrently) before the updated register is written back, 
 both threads read the same old value and overwrite each other's updates, causing increments to be lost.
 (B) and (C) enforce mutual exclusion so only one thread can execute the read-modify-write thus fully mitigating the problem.
 */




#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void* inc_none(void* arg) {
    for (long long i = 0; i < M; i++) {
        counter++;
    }
    return NULL;
}

void* inc_mutex(void* arg) {
    for (long long i = 0; i < M; i++) {
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* inc_spin(void* arg) {
    for (long long i = 0; i < M; i++) {
        pthread_spin_lock(&spinlock);
        counter++;
        pthread_spin_unlock(&spinlock);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Use one of those arguments to specify version: none , mutex , spin\n");
        return 1;
    }

    void* (*worker)(void*) = NULL;
    if (strcmp(argv[1], "none") == 0) worker = inc_none;
    else if (strcmp(argv[1], "mutex") == 0) worker = inc_mutex;
    else if (strcmp(argv[1], "spin") == 0) worker = inc_spin;
    else {
        printf("Invalid mode. Use: none, mutex, or spin\n");
        return 1;
    }

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    pthread_t threads[N];
    for (int i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }
    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Expected: %lld\n", (long long)N * M);
    printf("Actual:   %lld\n", counter);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);
    return 0;
}

