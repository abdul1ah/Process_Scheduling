// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342

#include <stdio.h>
#include <pthread.h>
#include "sema.h"

// shared data
int shared_data = 0;

// semaphore and mutex
semaphore sem;
pthread_mutex_t m;

// child thread using semaphore
void *child_sema(void *arg) {

    semaphore_wait(&sem);
    printf("child (semaphore) sees shared_data = %d\n", shared_data);
    semaphore_signal(&sem);

    return NULL;
}

// child thread using mutex
void *child_mutex(void *arg) {

    pthread_mutex_lock(&m);
    printf("child (mutex) sees shared_data = %d\n", shared_data);
    pthread_mutex_unlock(&m);

    return NULL;
}

int main() {

    pthread_t t1, t2;

    printf("project milestone 3 output:\n");

    // using semaphore
    semaphore_init(&sem, 1);

    pthread_create(&t1, NULL, child_sema, NULL);

    semaphore_wait(&sem);
    
    shared_data = 13;
    
    printf("parent (semaphore) sets shared_data = %d\n", shared_data);
    
    semaphore_signal(&sem);

    pthread_join(t1, NULL);
  
    semaphore_destroy(&sem);

    // using mutex
    pthread_mutex_init(&m, NULL);
  
    pthread_create(&t2, NULL, child_mutex, NULL);

    // parent modifies shared_data without locking first to show potential race
    shared_data = 27;
  
    printf("parent (mutex) sets shared_data = %d\n", shared_data);

    pthread_join(t2, NULL);
  
    pthread_mutex_destroy(&m);

    printf("terminated.\n");

    return 0;
}
