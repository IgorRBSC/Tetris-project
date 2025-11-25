#ifndef STACK_H
#define STACK_H

#define STACK_MAX 16
typedef char Piece;

typedef struct {
    Piece items[STACK_MAX];
    int top; // -1 se vazia
} Stack;

void stack_init(Stack *s);
int stack_is_empty(Stack *s);
int stack_is_full(Stack *s);
int stack_push(Stack *s, Piece p);
int stack_pop(Stack *s, Piece *out);
int stack_peek(Stack *s, Piece *out);
void stack_print(Stack *s);
int stack_size(Stack *s);

#endif
