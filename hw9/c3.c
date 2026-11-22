#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void* print_numbers(void* arg) {
    int thread_num = *(int*)arg;
    pid_t tid = gettid();

    for (int i = 1; i <= 5; i++) {
        printf("Thread %d (TID: %d): %d\n", thread_num, tid, i);
    }

    return NULL;
}

int main() {
    pthread_t threads[3];
    int thread_nums[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, print_numbers, &thread_nums[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
