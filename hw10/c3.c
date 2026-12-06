/*
The counting semaphores empty_slots and full_slots only track how many items or free spaces exist.
Multiple producers or multiple consumers can pass sem_wait at the same time when the buffer is neither full nor empty.
Without buffer_mutex, concurrent threads would read or write the same in or out pos indexes simultaneously,
corrupting the shared buffer array and indices.
*/



#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
#define P 3 
#define C 3 
#define K 8 

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t buffer_mutex;

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < K; i++) {
        int item = id * 10 + i;

        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        buffer[in_pos] = item;
        printf("Producer %d produced %d at %d\n", id, item, in_pos);
        in_pos = (in_pos + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    int total_items = P * K;
    int items_to_consume = total_items / C;

    for (int i = 0; i < items_to_consume; i++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);

        int item = buffer[out_pos];
        printf("Consumer %d consumed %d from %d\n", id, item, out_pos);
        out_pos = (out_pos + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
    }
    return NULL;
}

int main() {
    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    pthread_mutex_init(&buffer_mutex, NULL);

    pthread_t prod[P], cons[C];
    int prod_ids[P], cons_ids[C];

    for (int i = 0; i < P; i++) {
        prod_ids[i] = i + 1;
        pthread_create(&prod[i], NULL, producer, &prod_ids[i]);
    }
    for (int i = 0; i < C; i++) {
        cons_ids[i] = i + 1;
        pthread_create(&cons[i], NULL, consumer, &cons_ids[i]);
    }

    for (int i = 0; i < P; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < C; i++) pthread_join(cons[i], NULL);

    printf("All %d items produced and consumed.\n", P * K);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);
    return 0;
}
