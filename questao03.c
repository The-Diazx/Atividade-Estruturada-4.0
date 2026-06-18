#include <stdio.h>
#include <stdlib.h>

#define MAX 5

typedef struct {
    int dados[MAX];
    int inicio, fim, total;
} FilaCircular;

void initFila(FilaCircular *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int filaCheia(FilaCircular *f) { return f->total == MAX; }
int filaVazia(FilaCircular *f) { return f->total == 0; }

int enfileirar(FilaCircular *f, int val) {
    if (filaCheia(f)) return 0; 
    f->dados[f->fim] = val;
    f->fim = (f->fim + 1) % MAX; 
    f->total++;
    return 1;
}

int desenfileirar(FilaCircular *f, int *val) {
    if (filaVazia(f)) return 0; 
    *val = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;
    f->total--;
    return 1;
}

int main() {
    FilaCircular f;
    initFila(&f);
    int opcao, val;
    
    do {
        printf("\n--- MENU FILA CIRCULAR ---\n");
        printf("1. Enfileirar um valor inteiro nao nulo\n");
        printf("2. Desenfileirar um valor (exibir o dobro)\n");
        printf("3. Desenfileirar tudo (sem alteracoes)\n");
        printf("4. Terminar o programa\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                printf("Digite o valor (nao nulo): ");
                scanf("%d", &val);
                if (val == 0) {
                    printf("Valor invalido! Deve ser nao nulo.\n");
                } else {
                    if (enfileirar(&f, val)) printf("Valor enfileirado!\n");
                    else printf("Erro: Fila Cheia!\n");
                }
                break;
                
            case 2:
                if (desenfileirar(&f, &val)) {
                    printf("Valor removido. O dobro eh: %d\n", val * 2);
                } else {
                    printf("Erro: Fila Vazia!\n");
                }
                break;
                
            case 3:
                if (filaVazia(&f)) {
                    printf("Fila ja esta vazia!\n");
                } else {
                    printf("Desenfileirando tudo: ");
                    while (desenfileirar(&f, &val)) {
                        printf("%d ", val);
                    }
                    printf("\n");
                }
                break;
                
            case 4:
                printf("Encerrando...\n");
                break;
                
            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 4);
    
    return 0;
}