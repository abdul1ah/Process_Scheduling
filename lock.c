// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342

#include <stdio.h>
#include <pthread.h>

#define buffer_size 444

char buffer[buffer_size];

pthread_mutex_t mut_ex;             

// child thread functionality
void *child_thread(void *arg) {
    
    // wait for its turn (after parent allows it)
    pthread_mutex_lock(&mut_ex);
    
    printf("child thread read: %s", buffer);
    
    pthread_mutex_unlock(&mut_ex);
    
    return NULL;
}

int main() {

    pthread_t t;
     
    printf("project milestone 2 output:\n");

    pthread_mutex_init(&mut_ex, NULL);

    // lock before creating child so it does not proceed
    pthread_mutex_lock(&mut_ex);

    // child thread
    pthread_create(&t, NULL, child_thread, NULL);

    // parent reads input from user
    printf("parent thread: enter some text -> ");
    fgets(buffer, buffer_size, stdin);    // read one line from user

    // unlock for child
    pthread_mutex_unlock(&mut_ex);

    // wait for child to finish
    pthread_join(t, NULL);

    // final prompt for user
    printf("Press Enter to finish...");
    getchar();
    printf("Terminated\n");
    pthread_mutex_destroy(&mut_ex);

    return 0;
}
