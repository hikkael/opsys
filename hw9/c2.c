#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int size1 = 0;
int size2 = 0;

int calculate_sum(int arr[], int len) {
    int sum = 0;
    for (int i = 0; i < len; i++) {
        sum += arr[i];
    }
    return sum;
}

void* thread1_func(void* arg) {
    int* arr = (int*)arg;
    printf("Thread 1 sum: %d\n", calculate_sum(arr, size1));
    return NULL;
}

void* thread2_func(void* arg) {
    int* arr = (int*)arg;
    printf("Thread 2 sum: %d\n", calculate_sum(arr, size2));
    return NULL;
}

int main() {
    int size;
    printf("Enter array size: ");
    scanf("%d", &size);
    if (size < 2) {
        printf("Please enter an integer >= 2.\n");
        return 1;
    }

    int* dyn_arr = (int*)malloc(size * sizeof(int));
    if (dyn_arr == NULL) {
        perror("malloc failed");
        return 1;
    }

    printf("Array: ");
    int readr;
    for (int i = 0; i < size; i++) {
        scanf("%d", &readr);
        dyn_arr[i] = readr;
    }
    printf("\n");

    size1 = size / 2;
    size2 = size - size1;

    int half1[size1];
    int half2[size2];

    for (int i = 0; i < size1; i++) {
        half1[i] = dyn_arr[i];
    }
    for (int i = 0; i < size2; i++) {
        half2[i] = dyn_arr[size1 + i];
    }

    free(dyn_arr);

    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, thread1_func, half1) != 0) {
        perror("Failed to create thread 1");
        return 1;
    }

    if (pthread_create(&t2, NULL, thread2_func, half2) != 0) {
        perror("Failed to create thread 2");
        return 1;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
