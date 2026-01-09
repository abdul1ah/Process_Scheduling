// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342

#include <stdio.h>
#include <pthread.h>

// child thread function must be at top-level (standard C)
void *child_functionality(void *arg) {
    
    printf("hello child\n");
    
    return NULL;

}

int main() {

    pthread_t child;
    
    printf("project milestone 1 output:\n");

    // create the child thread
    pthread_create(&child, NULL, child_functionality, NULL);

    // printed by the parent thread AFTER the child thread 
    printf("hello parent\n");

    // wait for the child thread to terminate 
    pthread_join(child, NULL);

    return 0;
}
