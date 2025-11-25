#include <stdio.h>
#include <string.h>
#include "stack.h"

void stack_init(Stack *s){
    s->top = -1;
    for (int i=0;i<STACK_MAX;i++) s->items[i] = '.';
}

int stack_is_empty(Stack *s){ return s->top == -1; }
int stack_is_full(Stack *s){ return s->top == STACK_MAX-1; }

int stack_push(Stack *s, Piece p){
    if (stack_is_full(s)) return 0;
    s->top++;
    s->items[s->top] = p;
    return 1;
}

int stack_pop(Stack *s, Piece *out){
    if (stack_is_empty(s)) return 0;
    if (out) *out = s->items[s->top];
    s->items[s->top] = '.';
    s->top--;
    return 1;
}

int stack_peek(Stack *s, Piece *out){
    if (stack_is_empty(s)) return 0;
    if (out) *out = s->items[s->top];
    return 1;
}

void stack_print(Stack *s){
    printf("Pilha (top=%d): [", s->top);
    for (int i=s->top;i>=0;i--){
        printf("%c", s->items[i]);
        if (i>0) printf(" ");
    }
    printf("]\n");
}

int stack_size(Stack *s){ return s->top + 1; }
