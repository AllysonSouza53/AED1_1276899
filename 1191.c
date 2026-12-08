#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nodo{
    char conteudo;
    struct Nodo *pai;
    struct Nodo *esq;
    struct Nodo *dir; 
}Nodo;

 Nodo *createTree(){
    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if(novo == NULL)return NULL;

    novo->pai = NULL;
    novo->dir = NULL;
    novo->esq = NULL;

    return novo;

}

Nodo *addToTree(Nodo *pai, char conteudo){
    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if(novo == NULL)return;

    novo->pai = pai;
    novo->dir = NULL;
    novo->esq = NULL;
    novo->conteudo = conteudo;

    return novo;
}

Nodo *buildTree(int inicio, int final, int *indice, char *preFixo, char *inFixo, Nodo *pai) {
    if(inicio > final)
        return NULL;
    
    char conteudo = preFixo[*indice];
    (*indice)++;
}
void freeTree(Nodo *raiz){
    freeTree(raiz->esq);
    freeTree(raiz->dir);

    free(raiz);
}

void posFixo(Nodo *raiz){
    if(raiz == NULL)
        return;
    posFixo(raiz->esq);
    posFixo(raiz->dir);
    print("%c", raiz->conteudo);
}

void buidTree(Nodo *raiz){

}

int main(){
    char pre[27], pos[27];

    while(scanf("%26s %26s", &pre, &pos) == 2){

        Nodo *raiz = NULL;
        addToTree(raiz, NULL, pre[0]);


        poxFixo(raiz);

        freeTree(raiz);

    }


    
    return 0;
}