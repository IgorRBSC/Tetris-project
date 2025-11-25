# Tetris Stack - Estruturas Fila e Pilha (exemplo simples)

Projeto exemplo em C que demonstra:
- Fila circular para controle da sequência de peças (próximas peças).
- Pilha para reserva temporária de peças.
- Integração entre fila e pilha: troca entre frente da fila e topo da pilha, transferência, exibição.

Arquivos:
- `src/main.c` - interface simples em linha de comando para testar as operações.
- `src/queue.c`, `include/queue.h` - implementação da fila circular.
- `src/stack.c`, `include/stack.h` - implementação da pilha.
- `Makefile` - para compilar.
- `report.md` - pequeno relatório explicativo.

Como compilar:
```
make
```

Como executar:
```
./bin/tetris_stack
```

Exemplo de uso:
- Inserir peças na fila (aleatórias ou manual);
- Usar Reserva (pilha) para guardar peças;
- Trocar peças entre fila e pilha;
- Exibir estado atual.


