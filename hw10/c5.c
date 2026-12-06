/*
If semaphore is initialized to 1, it will act like a mutex, allowing only one thread to
print at a time and leaving the other K - 1 printers idle. 

If it's initialized to a value larger than K, too many threads can enter the printing section simultaneously,
violating the physical limit of K printers since it makes it act as if there are more than K printers.
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define K 3
#define N 5

sem_t printers;
pthread_mutex_t count_mutex;
int active_printers = 0;

void* print_job(void* arg) {
    int id = *(int*)arg;

    sem_wait(&printers);

    pthread_mutex_lock(&count_mutex);
    active_printers++;
    printf("Thread %d started printing. Active printers: %d out of %d \n", id, active_printers, K);
    pthread_mutex_unlock(&count_mutex);

    usleep(100000);

    pthread_mutex_lock(&count_mutex);
    active_printers--;
    printf("Thread %d finished printing. Active printers: %d out of %d \n", id, active_printers, K);
    pthread_mutex_unlock(&count_mutex);

    sem_post(&printers);
    return NULL;
}

int main() {
    sem_init(&printers, 0, K);
    pthread_mutex_init(&count_mutex, NULL);

    pthread_t threads[N];
    int ids[N];

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, print_job, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&printers);
    pthread_mutex_destroy(&count_mutex);
    return 0;
}
