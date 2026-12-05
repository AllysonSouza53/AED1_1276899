/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 14/10/2026
Objetivo    : Verificar se uma sequência de saída de vagões
              é possível utilizando uma pilha.
Dificuldade : Saída e entrada do beecrowd, entendimento do processo dos vagoes.
Uso de IA   : Interpretação do problema, consulta de linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo{
    int conteudo;
    struct Nodo *pai;
    struct Nodo *esq;
    struct Nodo *dir;
}Nodo;

Nodo *createTree(){

    Nodo *raiz = (Nodo *)malloc(sizeof(Nodo));

    if(raiz == NULL)return NULL;

    raiz->pai = NULL;
    raiz->esq = NULL;
    raiz->dir = NULL;

    return raiz;
}

int addToTree(Nodo *raiz, int conteudo){
    if(raiz == NULL)return 0;

    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if(novo == NULL)return 0;

    novo->conteudo = conteudo;
    novo->esq = NULL;
    novo->dir = NULL;

    Nodo *p = raiz;

    while(1){
        if(conteudo >= p->conteudo){
            raiz = p;
            p = p->dir;

            if(p == NULL){
                raiz->dir = novo;
                break;
            }
        }
        else{
            raiz = p;
            p = p->esq;

            if(p == NULL){
                raiz->esq = novo;
                break;
            }
        }

    }

    novo->pai = raiz;

    return 1;
}

void posfixo(Nodo *raiz){
    if(raiz == NULL)return;
    posfixo(raiz->esq);
    posfixo(raiz->dir);
    printf(" %d", raiz->conteudo);
}

void infixo(Nodo *raiz){
    if(raiz == NULL)return;
    infixo(raiz->esq);
    printf(" %d", raiz->conteudo);
    infixo(raiz->dir);
}

void prefixo(Nodo *raiz){
    if(raiz == NULL)return;
    printf(" %d", raiz->conteudo);
    prefixo(raiz->esq);
    prefixo(raiz->dir);
}

int main(){

    int c, n, conteudo;

    scanf("%d", &c);

    for(int i = 0; i < c; i++){

        Nodo *raiz = createTree();
        if(raiz == NULL)return 1;

        scanf("%d", &n);

        for(int j = 0; j < n; j++){

            scanf("%d", &conteudo);

            if(j==0)raiz->conteudo = conteudo;
            else if(!addToTree(raiz, conteudo))return 1;
        }

        printf("Case %d:\n", i+1);
        printf("Pre.:");
        prefixo(raiz);
        printf("\nIn..:");
        infixo(raiz);
        printf("\nPost:");
        posfixo(raiz);
        printf("\n\n");
    }

    return 0;
}

