// Operating System Project
// Name: Muhammad Abdullah
// Registration Number: 2023342


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>


// ---------- buffer ----------
typedef struct {
    int *data;
    int size;
    int count;
    pthread_mutex_t lock;
} buffer_t;


// create buffer
buffer_t *create_buffer(int size) {

    buffer_t *b = malloc(sizeof(buffer_t));

    b->data = malloc(sizeof(int) * size);

    b->size = size;
    b->count = 0;

    pthread_mutex_init(&b->lock, NULL);

    return b;
}


// destroy buffer
void destroy_buffer(buffer_t *b) {

    free(b->data);

    pthread_mutex_destroy(&b->lock);

    free(b);
}


// put value into buffer
void put_buffer(buffer_t *b, int val) {

    pthread_mutex_lock(&b->lock);

    if (b->count < b->size)
        b->data[b->count++] = val;

    pthread_mutex_unlock(&b->lock);
}


// get value from buffer
int get_buffer(buffer_t *b) {

    int val = -1;

    pthread_mutex_lock(&b->lock);

    if (b->count > 0)
        val = b->data[--b->count];

    pthread_mutex_unlock(&b->lock);

    return val;
}


// ---------- sequencer ----------
typedef struct {
    int ticket;
    pthread_mutex_t lock;
} sequencer_t;


sequencer_t seq = {0, PTHREAD_MUTEX_INITIALIZER};


// get next ticket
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


// wait until event counter reaches value
void await(int val) {

    pthread_mutex_lock(&ev.lock);

    while (ev.count < val)
        pthread_cond_wait(&ev.cond, &ev.lock);

    pthread_mutex_unlock(&ev.lock);
}


// ---------- random number ----------
int get_random_byte() {

    return rand() % 256;
}


// ---------- global exit flag ----------
int stop_threads = 0;


// ---------- producer ----------
void *producer(void *arg) {

    buffer_t *buf = (buffer_t *)arg;

    while (!stop_threads) {

        int t = ticket();

        int val = get_random_byte();

        put_buffer(buf, val);

        printf("producer[%d] -> %d\n", t, val);

        advance();

        sleep(1);
    }

    return NULL;
}


// ---------- consumer ----------
void *consumer(void *arg) {

    buffer_t *buf = (buffer_t *)arg;

    int next = 0;

    while (!stop_threads) {

        await(next++);

        int val = get_buffer(buf);

        if (val != -1)
            printf("consumer[%d] <- %d\n", next, val);
        else
            printf("buffer empty\n");

        sleep(1);
    }

    return NULL;
}


// ---------- main ----------
int main(int argc, char *argv[]) {

    srand(time(NULL));

    int buf_size = 5;
    int fill_level = 0;

    if (argc >= 2)
        buf_size = atoi(argv[1]);

    if (argc >= 3)
        fill_level = atoi(argv[2]);


    buffer_t *buf = create_buffer(buf_size);

    for (int i = 0; i < fill_level && i < buf_size; i++)
        put_buffer(buf, get_random_byte());


    printf("project milestone 5 output:\n");
    printf("Initial buffer fill level: %d\n", buf->count);


    pthread_t prod_thread, cons_thread;

    pthread_create(&prod_thread, NULL, producer, buf);
    pthread_create(&cons_thread, NULL, consumer, buf);


    char line[128];

    while (1) {

        printf("\nAvailable commands: produce | get | fill-level | exit\n");
        printf("cmd> ");

        if (!fgets(line, sizeof(line), stdin))
            break;

        line[strcspn(line, "\r\n")] = 0;

        if (strcmp(line, "exit") == 0) {

            printf("Exiting...\n");

            stop_threads = 1;  // signal threads to exit

            break;
        }

        else if (strcmp(line, "produce") == 0) {

            put_buffer(buf, get_random_byte());
        }

        else if (strcmp(line, "get") == 0) {

            int val = get_buffer(buf);

            if (val != -1)
                printf("got value: %d\n", val);
            else
                printf("buffer empty\n");
        }

        else if (strcmp(line, "fill-level") == 0) {

            printf("filled = %d\n", buf->count);
        }

        else {

            printf("Invalid command!\n");
        }
    }


    // wait for threads to exit
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    destroy_buffer(buf);

    printf("done.\n");

    return 0;
}
