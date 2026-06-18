#include <stdio.h>
#include <stdlib.h>

#define TAMANHO_MAX 5 // Define a capacidade máxima da fila

// Estrutura da Fila Sequencial Simples
typedef struct {
    int dados[TAMANHO_MAX];
    int inicio;
    int fim;
    int total_elementos;
} Fila;

// Função para inicializar a fila (Retorna void)
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total_elementos = 0;
}

// Verifica se está cheia: retorna 1 para sim, 0 para não
int filaCheia(Fila *f) {
    if (f->total_elementos == TAMANHO_MAX) {
        return 1; 
    }
    return 0;
}

// Verifica se está vazia: retorna 1 para sim, 0 para não
int filaVazia(Fila *f) {
    if (f->total_elementos == 0) {
        return 1;
    }
    return 0;
}

// Opção 1: Enfileirar modificada para VOID
void enfileirar(Fila *f, int valor) {
    // A própria função avisa o erro na tela e interrompe a execução com o 'return;'
    if (filaCheia(f)) {
        printf("\n[ERRO] A fila esta cheia! Nao e possivel enfileirar o elemento %d.\n", valor);
        return; // Sai da função sem fazer nada
    }
    
    f->dados[f->fim] = valor;
    f->fim = f->fim + 1; 
    f->total_elementos++;
    
    printf("\nElemento %d enfileirado com sucesso!\n", valor);
}

// Opção 2: Desenfileirar tudo e imprimir os múltiplos de 2 (Já era void)
void desenfileirarTudoEImprimirMultiplos2(Fila *f) {
    if (filaVazia(f)) {
        printf("\nA fila ja esta vazia!\n");
        return;
    }

    printf("\n--- Desenfileirando e filtrando (Multiplos de 2) ---\n");
    printf("Valores encontrados: ");
    
    int contagem_multiplos = 0;

    // Enquanto a fila NÃO estiver vazia (filaVazia retornar 0)
    while (filaVazia(f) == 0) {
        int valor_removido = f->dados[f->inicio];
        f->inicio = f->inicio + 1;
        f->total_elementos--;

        if (valor_removido % 2 == 0) {
            printf("[%d] ", valor_removido);
            contagem_multiplos++;
        }
    }
    
    if (contagem_multiplos == 0) {
        printf("Nenhum numero multiplo de 2 foi encontrado.");
    }
    printf("\n\nToda a fila foi esvaziada.\n");
    
    // Reinicializa a fila para novos usos
    inicializarFila(f);
}

// Função Principal (Menu Interativo)
int main() {
    Fila minha_fila;
    inicializarFila(&minha_fila);
    
    int opcao;
    int numero;

    do {
        printf("\n================ MENU FILA ================\n");
        printf("1. Enfileirar um numero inteiro positivo\n");
        printf("2. Desenfileirar tudo (Imprimir multiplos de 2)\n");
        printf("3. Terminar o programa\n");
        printf("===========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("\nDigite um numero inteiro positivo: ");
                scanf("%d", &numero);
                
                if (numero <= 0) {
                    printf("\n[ERRO] Por favor, digite apenas numeros maiores que zero.\n");
                } else {
                    // Chamamos a função diretamente, pois ela é void e não "devolve" nada
                    enfileirar(&minha_fila, numero);
                }
                break;

            case 2:
                desenfileirarTudoEImprimirMultiplos2(&minha_fila);
                break;

            case 3:
                printf("\nEncerrando o programa. Ate logo!\n");
                break;

            default:
                printf("\n[ERRO] Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 3);

    return 0;
}