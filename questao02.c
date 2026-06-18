#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100


typedef struct {
    char dados[MAX];
    int inicio, fim;
} Fila;


typedef struct {
    char dados[MAX];
    int topo;
} Pilha;

void initFila(Fila *f) { f->inicio = 0; f->fim = 0; }
int filaVazia(Fila *f) { return f->inicio == f->fim; }
void enfileirar(Fila *f, char c) {
    if (f->fim < MAX) f->dados[f->fim++] = c;
}
char desenfileirar(Fila *f) {
    if (!filaVazia(f)) return f->dados[f->inicio++];
    return '\0';
}


void initPilha(Pilha *p) { p->topo = -1; }
int pilhaVazia(Pilha *p) { return p->topo == -1; }
void empilhar(Pilha *p, char c) {
    if (p->topo < MAX - 1) p->dados[++p->topo] = c;
}
char desempilhar(Pilha *p) {
    if (!pilhaVazia(p)) return p->dados[p->topo--];
    return '\0';
}

int main() {
    Fila f; Pilha p;
    char str[MAX];
    
    initFila(&f);
    initPilha(&p);
    
    printf("Digite uma sequencia de caracteres: ");
    fgets(str, MAX, stdin);
    str[strcspn(str, "\n")] = '\0'; 
  

    for(int i = 0; str[i] != '\0'; i++) {
        enfileirar(&f, str[i]);
    }
    
    while(!filaVazia(&f)) {
        char c = desenfileirar(&f);
        if (isalpha(c)) {
            c = tolower(c); 
        }
        empilhar(&p, c);
    }
    
    printf("Resultado final: ");
    while(!pilhaVazia(&p)) {
        printf("%c", desempilhar(&p));
    }
    printf("\n");
    
    return 0;
}