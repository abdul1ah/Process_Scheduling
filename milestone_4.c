// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>


#ifdef __APPLE__
#include <dispatch/dispatch.h>
#endif


#define DEFAULT_BUFFER_SIZE 5
#define DEFAULT_FILL_LEVEL 0


// ---------- buffer ----------
typedef struct {

    int *data;

    int size;

    int count;

    pthread_mutex_t lock;

    pthread_cond_t not_empty;

    pthread_cond_t not_full;

} buffer_t;


// create buffer to store the values
buffer_t *create_buffer(int size) {

    buffer_t *b = malloc(sizeof(buffer_t));

    b->data = malloc(sizeof(int) * size);

    b->size = size;

    b->count = 0;

    pthread_mutex_init(&b->lock, NULL);

    pthread_cond_init(&b->not_empty, NULL);

    pthread_cond_init(&b->not_full, NULL);

    return b;

}

// destroy buffer and clean resources
void destroy_buffer(buffer_t *b) {

    free(b->data);

    pthread_mutex_destroy(&b->lock);

    pthread_cond_destroy(&b->not_empty);

    pthread_cond_destroy(&b->not_full);

    free(b);

}

// put value into buffer
void put_buffer(buffer_t *b, int val) {

    pthread_mutex_lock(&b->lock);

    while (b->count == b->size)
        pthread_cond_wait(&b->not_full, &b->lock);

    b->data[b->count++] = val;

    pthread_cond_signal(&b->not_empty);

    pthread_mutex_unlock(&b->lock);

}

// get value from buffer
int get_buffer(buffer_t *b) {

    int val;

    pthread_mutex_lock(&b->lock);

    while (b->count == 0)
        pthread_cond_wait(&b->not_empty, &b->lock);

    val = b->data[--b->count];

    pthread_cond_signal(&b->not_full);

    pthread_mutex_unlock(&b->lock);

    return val;

}


// ---------- sequencer ----------
typedef struct {

    int ticket;

    pthread_mutex_t lock;

} sequencer_t;


sequencer_t seq = {0, PTHREAD_MUTEX_INITIALIZER};

// get next ticket number
int ticket() {

    pthread_mutex_lock(&seq.lock);

    int t = seq.ticket++;

    pthread_mutex_unlock(&seq.lock);

    return t;

}


// ---------- event counter ----------
typedef struct {

    int count;

    pthread_mutex_t lock;

    pthread_cond_t cond;

} event_counter_t;


event_counter_t ev = {0, PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER};

// advance event counter
void advance() {

    pthread_mutex_lock(&ev.lock);

    ev.count++;

    pthread_cond_broadcast(&ev.cond);

    pthread_mutex_unlock(&ev.lock);

}

// wait for event counter to reach value
void await(int val) {

    pthread_mutex_lock(&ev.lock);

    while (ev.count < val)
        pthread_cond_wait(&ev.cond, &ev.lock);

    pthread_mutex_unlock(&ev.lock);

}


// ---------- random number ----------
int get_random_byte() {

    unsigned char byte;

    int fd = open("/dev/random", O_RDONLY);

    if (fd < 0)
        return rand() % 256;

    read(fd, &byte, 1);

    close(fd);

    return byte;

}


// ---------- producer ----------
void producer(buffer_t *buf) {

    int t = ticket();

    int val = get_random_byte();

    put_buffer(buf, val);

    printf("producer[%d] produced: %d\n", t, val);

    advance();

}


// ---------- consumer ----------
void consumer(buffer_t *buf) {

    await(1);

    int val = get_buffer(buf);

    printf("consumer consumed: %d\n", val);

    advance();

}



int main(int argc, char *argv[]) {

    int buf_size = DEFAULT_BUFFER_SIZE;

    int fill_level = DEFAULT_FILL_LEVEL;

    // read command line arguments
    if (argc >= 2)
        buf_size = atoi(argv[1]);

    if (argc >= 3)
        fill_level = atoi(argv[2]);


    buffer_t *buf = create_buffer(buf_size);


    // pre-fill buffer if argument provided
    for (int i = 0; i < fill_level && i < buf_size; i++)
        put_buffer(buf, get_random_byte());

    // display initial fill level and buffer values
    printf("Initial buffer fill level: %d\n", buf->count);
    printf("Buffer values: ");
    for (int i = 0; i < buf->count; i++)
        printf("%d ", buf->data[i]);
    printf("\n");


    printf("project milestone 4 output:\n");

    
    char line[128];
    
    
    while (1) {

        printf("\nAvailable commands: produce | get | fill-level | exit\n");

        printf("cmd> ");

        if (!fgets(line, sizeof(line), stdin))
            break;

        line[strcspn(line, "\r\n")] = 0;

        if (strcmp(line, "exit") == 0) {

            break;

        }

        else if (strcmp(line, "get") == 0) {



#ifdef __APPLE__
            
            dispatch_queue_t q = dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0);

            dispatch_async(q, ^{ consumer(buf); });

#else

            pthread_t t;

            pthread_create(&t, NULL, (void *(*)(void *))consumer, buf);

            pthread_detach(t);

#endif

        }

        else if (strcmp(line, "produce") == 0) {

#ifdef __APPLE__

            dispatch_queue_t q = dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0);

            dispatch_async(q, ^{ producer(buf); });

#else

            pthread_t t;

            pthread_create(&t, NULL, (void *(*)(void *))producer, buf);

            pthread_detach(t);

#endif

        }

        else if (strcmp(line, "fill-level") == 0) {

            printf("filled = %d\n", buf->count);

        }

        else {

            printf("Invalid command!\n");

        }

    }


    destroy_buffer(buf);

    printf("terminated.\n");

    return 0;

}
