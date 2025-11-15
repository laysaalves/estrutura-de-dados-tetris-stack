#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define TAM_FILA 5
#define TAM_PILHA 3

typedef struct {
    char tipo;
    int id;
} Peca;

typedef struct {
    Peca pecas[TAM_FILA];
    int frente;
    int tras;
    int tamanho;
} Fila;

typedef struct {
    Peca pecas[TAM_PILHA];
    int topo;
} Pilha;

Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L', 'J', 'S', 'Z'};
    Peca novaPeca;
    novaPeca.tipo = tipos[rand() % 7];
    novaPeca.id = id;
    return novaPeca;
}

void inicializarFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
}

bool filaCheia(Fila *fila) {
    return fila->tamanho == TAM_FILA;
}

bool filaVazia(Fila *fila) {
    return fila->tamanho == 0;
}

void enqueue(Fila *fila, Peca peca) {
    if (!filaCheia(fila)) {
        fila->tras = (fila->tras + 1) % TAM_FILA;
        fila->pecas[fila->tras] = peca;
        fila->tamanho++;
    }
}

Peca dequeue(Fila *fila) {
    Peca pecaRemovida = {0};
    if (!filaVazia(fila)) {
        pecaRemovida = fila->pecas[fila->frente];
        fila->frente = (fila->frente + 1) % TAM_FILA;
        fila->tamanho--;
    }
    return pecaRemovida;
}

void mostrarFila(Fila *fila) {
    printf("Fila: ");
    for (int i = 0, idx = fila->frente; i < fila->tamanho; i++, idx = (idx + 1) % TAM_FILA) {
        printf("[%c, %d] ", fila->pecas[idx].tipo, fila->pecas[idx].id);
    }
    printf("\n");
}

void inicializarPilha(Pilha *pilha) {
    pilha->topo = -1;
}

bool pilhaCheia(Pilha *pilha) {
    return pilha->topo == TAM_PILHA - 1;
}

bool pilhaVazia(Pilha *pilha) {
    return pilha->topo == -1;
}

void push(Pilha *pilha, Peca peca) {
    if (!pilhaCheia(pilha)) {
        pilha->pecas[++pilha->topo] = peca;
    }
}

Peca pop(Pilha *pilha) {
    Peca pecaRemovida = {0};
    if (!pilhaVazia(pilha)) {
        pecaRemovida = pilha->pecas[pilha->topo--];
    }
    return pecaRemovida;
}

void mostrarPilha(Pilha *pilha) {
    printf("Pilha: ");
    for (int i = 0; i <= pilha->topo; i++) {
        printf("[%c, %d] ", pilha->pecas[i].tipo, pilha->pecas[i].id);
    }
    printf("\n");
}

void trocarFrenteComTopo(Fila *fila, Pilha *pilha) {
    if (!filaVazia(fila) && !pilhaVazia(pilha)) {
        Peca temp = fila->pecas[fila->frente];
        fila->pecas[fila->frente] = pilha->pecas[pilha->topo];
        pilha->pecas[pilha->topo] = temp;
    }
}

void trocarTresPrimeiros(Fila *fila, Pilha *pilha) {
    if (fila->tamanho >= 3 && pilha->topo >= 2) {
        for (int i = 0; i < 3; i++) {
            int idxFila = (fila->frente + i) % TAM_FILA;
            Peca temp = fila->pecas[idxFila];
            fila->pecas[idxFila] = pilha->pecas[pilha->topo - i];
            pilha->pecas[pilha->topo - i] = temp;
        }
    }
}

int main() {
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    for (int i = 0; i < TAM_FILA; i++) {
        enqueue(&fila, gerarPeca(i + 1));
    }

    int opcao;
    do {
        printf("\nMenu:\n");
        printf("1 - Jogar peça\n");
        printf("2 - Reservar peça\n");
        printf("3 - Usar peça reservada\n");
        printf("4 - Trocar peça da frente com topo da pilha\n");
        printf("5 - Trocar 3 primeiros da fila com os 3 da pilha\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                Peca jogada = dequeue(&fila);
                printf("Peça jogada: [%c, %d]\n", jogada.tipo, jogada.id);
                enqueue(&fila, gerarPeca(jogada.id + TAM_FILA));
                break;
            }
            case 2: {
                if (!filaVazia(&fila) && !pilhaCheia(&pilha)) {
                    push(&pilha, dequeue(&fila));
                } else {
                    printf("Não foi possível reservar a peça.\n");
                }
                break;
            }
            case 3: {
                if (!pilhaVazia(&pilha)) {
                    Peca usada = pop(&pilha);
                    printf("Peça usada: [%c, %d]\n", usada.tipo, usada.id);
                } else {
                    printf("A pilha está vazia.\n");
                }
                break;
            }
            case 4: {
                trocarFrenteComTopo(&fila, &pilha);
                break;
            }
            case 5: {
                trocarTresPrimeiros(&fila, &pilha);
                break;
            }
            case 0: {
                printf("Saindo...\n");
                break;
            }
            default: {
                printf("Opção inválida!\n");
                break;
            }
        }

        mostrarFila(&fila);
        mostrarPilha(&pilha);

    } while (opcao != 0);

    return 0;
}