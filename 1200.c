/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 06/12/2026
Objetivo    : Criar funções de inserção, busca e percursos em árvore binária de busca.
Dificuldade : Logica de saída (Espaços do beecrowd) e inserção recusiva.
Uso de IA   : Interpretação do problema, consulta de linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
    Estrutura de um nó da Árvore Binária de Busca (ABP).

    conteudo: armazena o caractere do nó.
    pai:      aponta para o nó pai.
    esq:      aponta para o filho esquerdo.
    dir:      aponta para o filho direito.
*/
typedef struct Nodo{
    char conteudo;
    struct Nodo *pai;
    struct Nodo *esq;
    struct Nodo *dir;
} Nodo;

/*
    Variável global utilizada para controlar a impressão dos caracteres
    nos percursos da árvore.

    1: indica que nenhum caractere foi impresso ainda.
    0: indica que pelo menos um caractere já foi impresso.

    Dessa forma, conseguimos colocar espaços entre os caracteres,
    sem adicionar espaços no início ou no final da saída.
*/
int primeiro;

/*
    Função: addToTree

    Objetivo: inserir recursivamente um novo caractere na ABP.

    Parâmetros:
    raiz:    endereço do ponteiro da posição atual da árvore.
    pai:     ponteiro para o nó pai da posição atual.
    conteudo: caractere que será inserido.

    Funcionamento:
    1. Se a posição atual estiver vazia, cria um novo nó.
    2. Inicializa os dados e os ponteiros do novo nó.
    3. Conecta o novo nó à árvore.
    4. Se o caractere for menor que o nó atual, continua pela esquerda.
    5. Se for maior, continua pela direita.

    A recursão termina quando encontra uma posição vazia.
*/
void addToTree(Nodo **raiz, Nodo *pai, char conteudo){

    // Verifica se a posição atual da árvore está vazia.
    if(*raiz == NULL){

        // Aloca memória para criar um novo nó.
        Nodo *novo = (Nodo *)malloc(sizeof(Nodo));

        // Se a alocação falhar, encerra a função.
        if(novo == NULL)return;

        // Inicializa o conteúdo e os ponteiros do novo nó.
        novo->conteudo = conteudo;
        novo->pai = pai;
        novo->esq = NULL;
        novo->dir = NULL;

        // Conecta o novo nó à posição vazia da árvore.
        *raiz = novo;
    }

    // Se o caractere for menor que o nó atual,
    // continua a inserção na subárvore esquerda.
    if(conteudo < (*raiz)->conteudo){

        // Passa o endereço do ponteiro esquerdo para permitir
        // que a chamada recursiva modifique essa posição.
        // O nó atual será o pai da próxima posição.
        addToTree(&(*raiz)->esq, *raiz, conteudo);

    // Se o caractere for maior, continua pela direita.
    }else if(conteudo > (*raiz)->conteudo){

        // Passa o endereço do ponteiro direito e define
        // o nó atual como pai da próxima posição.
        addToTree(&(*raiz)->dir, *raiz, conteudo);
    }
}

/*
    Função: searchInTheTree

    Objetivo: procurar um caractere na ABP.

    Parâmetros:
    raiz:     ponteiro para o nó a partir do qual a busca começa.
    conteudo: caractere que será procurado.

    Retorno:
    1: caractere encontrado.
    0: caractere não encontrado.

    Funcionamento:
    1. Se o ponteiro atual for NULL, o caractere não existe.
    2. Se o conteúdo do nó atual for igual ao procurado, retorna 1.
    3. Se o caractere procurado for menor, busca pela esquerda.
    4. Caso contrário, busca pela direita.
*/
int searchInTheTree(Nodo *raiz, char conteudo){

    // Condição de parada: chegou a uma posição vazia.
    if(raiz == NULL)return 0;

    // Verifica se o caractere procurado está no nó atual.
    if(raiz->conteudo == conteudo)return 1;

    // Se o caractere procurado for menor,
    // continua a busca na subárvore esquerda.
    if(conteudo < raiz->conteudo)
        return searchInTheTree(raiz->esq, conteudo);

    // Se for maior, continua a busca na subárvore direita.
    return searchInTheTree(raiz->dir, conteudo);
}

/*
    Função: posFixo

    Objetivo: percorrer a árvore no percurso pós-fixo.

    Ordem de visita:
    1. Subárvore esquerda.
    2. Subárvore direita.
    3. Nó atual.

    A variável global 'primeiro' controla os espaços
    entre os caracteres impressos.
*/
void posFixo(Nodo *raiz){

    // Condição de parada: não existe nó nesta posição.
    if(raiz == NULL)return;

    // Primeiro percorre toda a subárvore esquerda.
    posFixo(raiz->esq);

    // Depois percorre toda a subárvore direita.
    posFixo(raiz->dir);

    // Se já houve uma impressão, adiciona um espaço.
    if(primeiro == 0)printf(" ");

    // Imprime o conteúdo do nó atual.
    printf("%c", raiz->conteudo);

    // Indica que pelo menos um caractere já foi impresso.
    primeiro = 0;
}

/*
    Função: preFixo

    Objetivo: percorrer a árvore no percurso pré-fixo.

    Ordem de visita:
    1. Nó atual.
    2. Subárvore esquerda.
    3. Subárvore direita.

    A variável global 'primeiro' controla os espaços
    entre os caracteres impressos.
*/
void preFixo(Nodo *raiz){

    // Condição de parada: não existe nó nesta posição.
    if(raiz == NULL)return;

    // Se já houve uma impressão, adiciona um espaço.
    if(primeiro == 0)printf(" ");

    // Imprime primeiro o conteúdo do nó atual.
    printf("%c", raiz->conteudo);

    // Indica que pelo menos um caractere já foi impresso.
    primeiro = 0;

    // Percorre a subárvore esquerda.
    preFixo(raiz->esq);

    // Percorre a subárvore direita.
    preFixo(raiz->dir);
}

/*
    Função: inFixo

    Objetivo: percorrer a árvore no percurso in-fixo.

    Ordem de visita:
    1. Subárvore esquerda.
    2. Nó atual.
    3. Subárvore direita.

    Como se trata de uma ABP, esse percurso imprime
    os caracteres em ordem crescente.

    A variável global 'primeiro' controla os espaços
    entre os caracteres impressos.
*/
void inFixo(Nodo *raiz){

    // Condição de parada: não existe nó nesta posição.
    if(raiz == NULL)return;

    // Primeiro percorre a subárvore esquerda.
    inFixo(raiz->esq);

    // Se já houve uma impressão, adiciona um espaço.
    if(primeiro == 0)printf(" ");

    // Imprime o conteúdo do nó atual.
    printf("%c", raiz->conteudo);

    // Indica que pelo menos um caractere já foi impresso.
    primeiro = 0;

    // Por último, percorre a subárvore direita.
    inFixo(raiz->dir);
}

/*
    Função principal.

    Responsável por:
    1. Inicializar a árvore.
    2. Ler os comandos até o final da entrada (EOF).
    3. Identificar a operação solicitada.
    4. Executar a função correspondente.
*/

void freeTree(Nodo *raiz) {
    if (raiz == NULL) return;

    freeTree(raiz->esq);
    freeTree(raiz->dir);

    free(raiz);
}

int main(){

    // c armazena o caractere utilizado nas operações.
    // op armazena o comando recebido.
    char c, op[8];

    // Inicializa a árvore vazia.
    Nodo *raiz = NULL;

    // Lê os comandos até atingir o final da entrada (EOF).
    while(scanf("%7s", op) != EOF){

        // Comando I: inserção de um caractere na árvore.
        if(strcmp(op, "I") == 0){

            // Lê o caractere que será inserido.
            scanf(" %c", &c);

            // Insere o caractere na árvore.
            addToTree(&raiz, NULL, c);

        // Comando P: busca de um caractere na árvore.
        }else if(strcmp(op, "P") == 0){

            // Lê o caractere que será procurado.
            scanf(" %c", &c);

            // Verifica se o caractere existe na árvore.
            if(searchInTheTree(raiz, c)){
                printf("%c existe\n", c);
            }else{
                printf("%c nao existe\n", c);
            }

        // Comando INFIXA: executa o percurso in-fixo.
        }else if(strcmp(op, "INFIXA") == 0){

            // Reinicia o controle de espaçamento.
            primeiro = 1;

            // Executa o percurso.
            inFixo(raiz);

            // Finaliza a linha de saída.
            printf("\n");

        // Comando PREFIXA: executa o percurso pré-fixo.
        }else if(strcmp(op, "PREFIXA") == 0){

            // Reinicia o controle de espaçamento.
            primeiro = 1;

            // Executa o percurso.
            preFixo(raiz);

            // Finaliza a linha de saída.
            printf("\n");

        // Comando POSFIXA: executa o percurso pós-fixo.
        }else if(strcmp(op, "POSFIXA") == 0){

            // Reinicia o controle de espaçamento.
            primeiro = 1;

            // Executa o percurso.
            posFixo(raiz);

            // Finaliza a linha de saída.
            printf("\n");
        }
    }

    freeTree(raiz); // Libera a memória alocada para a árvore.

    // Encerra a execução do programa.
    return 0;
}
