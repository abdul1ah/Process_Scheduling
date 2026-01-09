// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342

#ifndef SEMA_H
#define SEMA_H

#include <pthread.h>

// semaphore structure
typedef struct {
    int value;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} semaphore;

// function prototypes
void semaphore_init(semaphore *s, int value);
void semaphore_wait(semaphore *s);
void semaphore_signal(semaphore *s);
void semaphore_destroy(semaphore *s);

#endif
