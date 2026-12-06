/*
In short critical sections, spinlocks are often faster than mutex  because waiting threads avoid the overhead of 
OS kernel context switches and acquire the lock the instant it frees up. However, in long critical
sections , spinlocks become significantly worse because waiting threads continuously burn 
100% CPU cycles busy-waiting instead of yielding the core resulting in much slower runtime.
*/



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_DEPOSIT 4
#define NUM_WITHDRAW 4
#define ITERATIONS 1000

long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int use_spin = 0;
int long_cs = 0;

void* deposit(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        if (use_spin) pthread_spin_lock(&spinlock);
        else pthread_mutex_lock(&mutex);

        balance++;
        if (long_cs) usleep(100);

        if (use_spin) pthread_spin_unlock(&spinlock);
        else pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* withdraw(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        if (use_spin) pthread_spin_lock(&spinlock);
        else pthread_mutex_lock(&mutex);

        balance--;
        if (long_cs) usleep(100);

        if (use_spin) pthread_spin_unlock(&spinlock);
        else pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Use mutex|spin and short|long \n");
        return 1;
    }

    if (strcmp(argv[1], "spin") == 0) use_spin = 1;
    else if (strcmp(argv[1], "mutex") != 0) return 1;

    if (strcmp(argv[2], "long") == 0) long_cs = 1;
    else if (strcmp(argv[2], "short") != 0) return 1;

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    pthread_t dep_threads[NUM_DEPOSIT];
    pthread_t wit_threads[NUM_WITHDRAW];

    for (int i = 0; i < NUM_DEPOSIT; i++)
        pthread_create(&dep_threads[i], NULL, deposit, NULL);
    for (int i = 0; i < NUM_WITHDRAW; i++)
        pthread_create(&wit_threads[i], NULL, withdraw, NULL);

    for (int i = 0; i < NUM_DEPOSIT; i++)
        pthread_join(dep_threads[i], NULL);
    for (int i = 0; i < NUM_WITHDRAW; i++)
        pthread_join(wit_threads[i], NULL);

    printf("Mode: %s + %s | Final balance: %lld\n", argv[1], argv[2], balance);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spinlock);
    return 0;
}
