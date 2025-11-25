#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_MAX 16

typedef char Piece; // 'I','O','T','S','Z','J','L' ou '.' vazio

typedef struct {
    Piece items[QUEUE_MAX];
    int head; // index of front
    int tail; // index of next insert
    int size;
} Queue;

// inicializa a fila
void queue_init(Queue *q);

// retorna 1 se vazia
int queue_is_empty(Queue *q);

// retorna 1 se cheia
int queue_is_full(Queue *q);

// insere (enqueue). retorna 1 se ok, 0 se cheia
int queue_enqueue(Queue *q, Piece p);

// remove (dequeue). retorna 1 se ok e coloca peça em *out, 0 se vazia
int queue_dequeue(Queue *q, Piece *out);

// olhar frente sem remover. retorna 1 se ok
int queue_front(Queue *q, Piece *out);

// exibe a fila (para debug)
void queue_print(Queue *q);

// troca os primeiros n elementos com um array externo (usado na operação de troca)
int queue_peek_n(Queue *q, Piece *buf, int n);

// substitui os primeiros n elementos (usado na operação de troca)
int queue_replace_n(Queue *q, Piece *buf, int n);

#endif
