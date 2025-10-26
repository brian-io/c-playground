#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct CircularBuffer{   
    void *buffer;       // contiguous block: capacity * sz bytes
    size_t head;        // index of next read (0...capacity-1)
    size_t tail;        // index of next write (0...capacity-1)
    size_t capacity;    // number of elements the buffer can hold
    size_t count;       // current number of elements stored
    size_t sz;          // size of each element in bytes
    bool pow2;          // whether the capacity is power-of-two (for fast wrap)
} CircularBuffer;

/* Return 0 on success, non-zero on error*/

int cb_init(CircularBuffer *pCircularBuffer, size_t capacity, size_t sz) {

    if (pCircularBuffer == NULL || capacity == 0 || sz == 0) return -1;

    pCircularBuffer->buffer = malloc(capacity * sz );

    if (pCircularBuffer->buffer == NULL) return -2;
   
    // handle error
    pCircularBuffer->capacity = capacity;
    pCircularBuffer->sz = sz;
    pCircularBuffer->count = 0;
    pCircularBuffer->head = 0;
    pCircularBuffer->tail = 0;
    pCircularBuffer->pow2 = ( (capacity & (capacity - 1)) == 0 ); //true if power of two

    return 0;
}

void cb_free(CircularBuffer *pCircularBuffer) {
    if (pCircularBuffer == NULL) return;
    
    free(pCircularBuffer->buffer);

    // clear other fields too just to be safe
    pCircularBuffer->buffer = NULL;
    pCircularBuffer->capacity = pCircularBuffer->sz = pCircularBuffer->head = pCircularBuffer->tail = 0;
    pCircularBuffer->pow2 = false;
}

int cb_write(CircularBuffer *pCircularBuffer, const void *item) {

    if (pCircularBuffer == NULL || item == NULL) return -2;

    if(pCircularBuffer->count == pCircularBuffer->capacity){
        //handle error
        return -1; // full
    }

    char *dest = (char *)pCircularBuffer->buffer + (pCircularBuffer->tail * pCircularBuffer->sz);

    memcpy(dest, item, pCircularBuffer->sz);

    if(pCircularBuffer->pow2) {
        pCircularBuffer->tail = (pCircularBuffer->tail + 1) & (pCircularBuffer->capacity - 1);
    } else {
        pCircularBuffer->tail = (pCircularBuffer->tail + 1) % pCircularBuffer->capacity;
    }
    pCircularBuffer->count++;

    return 0;
}

int cb_read(CircularBuffer *pCircularBuffer, void *item) {

    if (pCircularBuffer == NULL || item == NULL) return -2;

    if(pCircularBuffer->count == 0){
        //handle error
        return -1; //empty
    }

    char *src = (char *)pCircularBuffer->buffer + (pCircularBuffer->head * pCircularBuffer->sz);

    memcpy(item, src, pCircularBuffer->sz);

    if(pCircularBuffer->pow2) {
        pCircularBuffer->head = (pCircularBuffer->head + 1) & (pCircularBuffer->capacity - 1);
    } else {
        pCircularBuffer->head = (pCircularBuffer->head + 1) % pCircularBuffer->capacity;
    }

    pCircularBuffer->count--;

    return 0;
}

bool cb_is_empty(const CircularBuffer *pCircularBuffer) {
    return (pCircularBuffer == NULL) ? true : (pCircularBuffer->count == 0);
}

bool cb_is_full(const CircularBuffer *pCircularBuffer) {
    return (pCircularBuffer == NULL) ? true : (pCircularBuffer->count == pCircularBuffer->capacity);
}

/*
    Return 0, if not full and write 
    return 1, if full and write
    return -1 for invalid arguments
*/

int cb_write_overwrite(CircularBuffer *pCircularBuffer, const void *item) {

    if (pCircularBuffer == NULL || item == NULL) return -2;

    bool full = pCircularBuffer->count == pCircularBuffer->capacity;

    if (full){
        //handle overwriting
        if (pCircularBuffer->pow2) {
            pCircularBuffer->head = (pCircularBuffer->head + 1) & (pCircularBuffer->capacity - 1);
        } else {
            pCircularBuffer->head = (pCircularBuffer->head + 1) % pCircularBuffer->capacity;
        }

     } else {
        pCircularBuffer->count++;
    }

    char *dest = (char *)pCircularBuffer->buffer + (pCircularBuffer->tail * pCircularBuffer->sz);

    memcpy(dest, item, pCircularBuffer->sz);

    if(pCircularBuffer->pow2) {
        pCircularBuffer->tail = (pCircularBuffer->tail + 1) & (pCircularBuffer->capacity - 1);
    } else {
        pCircularBuffer->tail = (pCircularBuffer->tail + 1) % pCircularBuffer->capacity;
    }



    return full ? 1 : 0;
}

int main(void) 
{

    CircularBuffer cb;

    if (cb_init(&cb, 8, sizeof(int)) != 0) {
        fprintf(stderr, "Failed to initialie the buffer\n");
        return 1;
    }

    // Write 1..8 into buffer
    for (int i = 0; i < 67; ++i) {
        int ret = cb_write(&cb, &i);

        if(ret != 0) {
            printf("buffer full at write %d\n", i);
            break;
        }
    }

    // read 5 values
    for (int i = 0; i < 5; ++i) {
        int val;

        int ret = cb_read(&cb, &val);

        if(ret == 0) {
            printf("Read: %d\n", val);
        } else {
            printf("Buffer empty.\n");
        }

    }

    //  try to write more values to exercise wrap
    for (int i = 100; i <= 109; ++i) {

        int ret = cb_write_overwrite(&cb, &i);

        if(ret == 0) {
            printf("Wrote: %d\n", i);
        } else if (ret == 1) {
            printf("Overwrite occured: %d \n", i);
        }
    }

    // drain the remaining items
    while (!cb_is_empty(&cb)) 
    {
        int v;
        cb_read(&cb, &v);
        printf("drain: %d\n", v);
    }

    cb_free(&cb);

    return 0;
    


}


