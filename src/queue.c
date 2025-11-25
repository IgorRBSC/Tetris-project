#include <stdio.h>
#include <string.h>
#include "queue.h"

void queue_init(Queue *q) {
    q->head = 0;
    q->tail = 0;
    q->size = 0;
    for (int i=0;i<QUEUE_MAX;i++) q->items[i] = '.';
}

int queue_is_empty(Queue *q){ return q->size == 0; }
int queue_is_full(Queue *q){ return q->size == QUEUE_MAX; }

int queue_enqueue(Queue *q, Piece p){
    if (queue_is_full(q)) return 0;
    q->items[q->tail] = p;
    q->tail = (q->tail + 1) % QUEUE_MAX;
    q->size++;
    return 1;
}

int queue_dequeue(Queue *q, Piece *out){
    if (queue_is_empty(q)) return 0;
    if (out) *out = q->items[q->head];
    q->items[q->head] = '.';
    q->head = (q->head + 1) % QUEUE_MAX;
    q->size--;
    return 1;
}

int queue_front(Queue *q, Piece *out){
    if (queue_is_empty(q)) return 0;
    if (out) *out = q->items[q->head];
    return 1;
}

void queue_print(Queue *q){
    printf("Fila (size=%d): [", q->size);
    for (int i=0;i<q->size;i++){
        int idx = (q->head + i) % QUEUE_MAX;
        printf("%c", q->items[idx]);
        if (i < q->size-1) printf(" ");
    }
    printf("]\n");
}

int queue_peek_n(Queue *q, Piece *buf, int n){
    if (n > q->size) return 0;
    for (int i=0;i<n;i++) buf[i] = q->items[(q->head + i) % QUEUE_MAX];
    return 1;
}

int queue_replace_n(Queue *q, Piece *buf, int n){
    if (n > q->size) return 0;
    for (int i=0;i<n;i++) q->items[(q->head + i) % QUEUE_MAX] = buf[i];
    return 1;
}
