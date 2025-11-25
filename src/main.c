#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
#include "stack.h"

// gera peça aleatória
char rand_piece(){
    const char pieces[] = "IOTSZJL";
    return pieces[rand() % 7];
}

void menu(){
    printf("\n=== Tetris Stack - Demo ===\n");
    printf("1) Inserir peça aleatória na fila\n");
    printf("2) Remover peça da fila\n");
    printf("3) Empurrar peça da fila para pilha (reserve)\n");
    printf("4) Recuperar peça da pilha para fila (front)\n");
    printf("5) Trocar frente da fila com topo da pilha\n");
    printf("6) Trocar toda a pilha com primeiros N da fila\n");
    printf("7) Exibir fila e pilha\n");
    printf("8) Popular fila com N peças aleatórias\n");
    printf("0) Sair\n");
    printf("Escolha: ");
}

int main(){
    srand((unsigned)time(NULL));
    Queue q;
    Stack s;
    queue_init(&q);
    stack_init(&s);
    int opt;
    do {
        menu();
        if (scanf("%d", &opt) != 1) { while(getchar()!= '\\n'); continue; }
        if (opt == 1){
            char p = rand_piece();
            if (queue_enqueue(&q, p)) printf("Inserido '%c' na fila.\n", p);
            else printf("Fila cheia!\n");
        } else if (opt == 2){
            char out;
            if (queue_dequeue(&q, &out)) printf("Removido '%c' da fila.\n", out);
            else printf("Fila vazia!\n");
        } else if (opt == 3){
            char front;
            if (!queue_front(&q, &front)) { printf("Fila vazia!\n"); }
            else {
                if (stack_push(&s, front)) {
                    // remove da fila
                    queue_dequeue(&q, NULL);
                    printf("Movido '%c' da fila para pilha (reserve).\n", front);
                } else {
                    printf("Pilha cheia!\n");
                }
            }
        } else if (opt == 4){
            char temp;
            if (!stack_pop(&s, &temp)) { printf("Pilha vazia!\n"); }
            else {
                if (queue_enqueue(&q, temp)) printf("Recuperado '%c' da pilha para o final da fila.\n", temp);
                else { printf("Fila cheia! devolvendo para a pilha.\n"); stack_push(&s, temp); }
            }
        } else if (opt == 5){
            char f, t;
            if (!queue_front(&q, &f)) { printf("Fila vazia!\n"); continue; }
            if (!stack_peek(&s, &t)) { printf("Pilha vazia!\n"); continue; }
            // swap: replace front and top
            // remove front and top, then insert swapped
            queue_dequeue(&q, NULL);
            stack_pop(&s, NULL);
            queue_enqueue(&q, t); // new element goes to tail; to keep front replaced we will shift elements
            // to maintain order, we will rotate queue so that new element becomes front
            // simple way: move tail->front by rotating size-1 times
            int rotations = q.size - 1;
            for (int i=0;i<rotations;i++){
                char tmp;
                queue_dequeue(&q, &tmp);
                queue_enqueue(&q, tmp);
            }
            stack_push(&s, f);
            printf("Trocado frente '%c' <-> topo '%c'.\n", f, t);
        } else if (opt == 6){
            int n;
            printf("Quantos elementos da fila trocar com a pilha? ");
            if (scanf("%d",&n) != 1){ while(getchar()!='\n'); continue; }
            if (n <=0) { printf("Valor inválido.\n"); continue; }
            if (n > q.size) { printf("A fila tem apenas %d elementos.\n", q.size); continue; }
            if (n > STACK_MAX) { printf("Pilha suporta no máximo %d elementos.\n", STACK_MAX); continue; }
            // pegar primeiros n da fila
            Piece buf[STACK_MAX];
            if (!queue_peek_n(&q, buf, n)) { printf("Erro ao obter primeiros n.\n"); continue; }
            // pegar pilha atual em array
            Piece stackbuf[STACK_MAX];
            int ssz = stack_size(&s);
            for (int i=0;i<ssz;i++) stackbuf[i] = s.items[i];
            // substituir primeiros n da fila pela pilha (em ordem: topo->base -> front->...)
            // vamos colocar os elementos da pilha do topo primeiro
            Piece newFront[STACK_MAX];
            for (int i=0;i<n;i++){
                if (i < ssz) newFront[i] = s.items[ssz-1 - i]; // top first
                else newFront[i] = '.'; // vazio
            }
            if (!queue_replace_n(&q, newFront, n)) { printf("Erro ao substituir\n"); continue; }
            // reconstruir pilha com os antigos n elementos da fila (mantendo ordem: primeiro elemento vira base)
            stack_init(&s);
            // push em ordem: primeiro dos n vira base, então push sequencialmente
            for (int i=0;i<n;i++){
                stack_push(&s, buf[i]);
            }
            printf("Troca efetuada: pilha <-> primeiros %d da fila.\n", n);
        } else if (opt == 7){
            queue_print(&q);
            stack_print(&s);
        } else if (opt == 8){
            int n;
            printf("Quantas peças inserir? ");
            if (scanf("%d",&n) != 1){ while(getchar()!='\n'); continue; }
            for (int i=0;i<n;i++){
                char p = rand_piece();
                if (!queue_enqueue(&q, p)) { printf("Fila cheia ao inserir %d/%d\n", i+1, n); break; }
            }
            printf("Operação concluída.\n");
        } else if (opt == 0){
            printf("Saindo...\n");
        } else {
            printf("Opção inválida.\n");
        }
    } while(opt != 0);

    return 0;
}
