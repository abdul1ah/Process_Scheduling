// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342

#include <stdio.h>
#include <pthread.h>
#include "sema.h"

// initialize semaphore
void semaphore_init(semaphore *s, int value) {

    s->value = value;

    pthread_mutex_init(&s->mutex, NULL);
    pthread_cond_init(&s->cond, NULL);
}

// wait (down)
void semaphore_wait(semaphore *s) {

    pthread_mutex_lock(&s->mutex);

    while (s->value == 0) {
        pthread_cond_wait(&s->cond, &s->mutex);
    }

    s->value--;

    pthread_mutex_unlock(&s->mutex);
}

// signal (up)
void semaphore_signal(semaphore *s) {

    pthread_mutex_lock(&s->mutex);

    s->value++;
    pthread_cond_signal(&s->cond);

    pthread_mutex_unlock(&s->mutex);
}

// destroy semaphore
void semaphore_destroy(semaphore *s) {

    pthread_mutex_destroy(&s->mutex);
    pthread_cond_destroy(&s->cond);
}
