/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 05/12/2026
Objetivo    : Reconstruir árvore a partir de prefixo e infixo e imprimir em posfixo
Dificuldade : Recursão do Builder e construção de sua lógica.
Uso de IA   : Interpretação do problema, consulta de linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

/*
 * Estrutura Nodo:
 * Representa um nó da árvore binária.
 *
 * conteudo: armazena o caractere correspondente ao nó.
 * pai     : ponteiro para o nó pai.
 * esq     : ponteiro para o filho esquerdo.
 * dir     : ponteiro para o filho direito.
 */
typedef struct Nodo{
    char conteudo;
    struct Nodo *pai;
    struct Nodo *esq;
    struct Nodo *dir;
}Nodo;

/*
 * Função: createTree
 * Objetivo: Alocar dinamicamente a memória necessária para um novo nó.
 *
 * Retorno:
 * - Ponteiro para o nó criado, caso a alocação seja bem-sucedida.
 * - NULL, caso ocorra uma falha na alocação.
 *
 * Os ponteiros pai, esq e dir são inicializados com NULL,
 * indicando que o nó ainda não possui ligações com outros nós.
 */
Nodo *createTree(){
    
    Nodo *raiz = (Nodo *)malloc(sizeof(Nodo));

    if(raiz == NULL)return NULL;

    raiz->pai = NULL;
    raiz->esq = NULL;
    raiz->dir = NULL;

    return raiz;
}

/*
 * Função: Buider
 * Objetivo: Reconstruir recursivamente uma árvore binária
 * a partir dos percursos em pré-ordem e em ordem.
 *
 * Parâmetros:
 * pre     : string contendo o percurso em pré-ordem.
 * in      : string contendo o percurso em ordem.
 * tamanho : quantidade de nós pertencentes à subárvore atual.
 *
 * Funcionamento:
 * 1. Cria um novo nó para representar a raiz da subárvore.
 * 2. O primeiro caractere de pre é definido como a raiz.
 * 3. Procura a posição da raiz na string in.
 * 4. Os caracteres anteriores à raiz em in representam
 *    a subárvore esquerda.
 * 5. Os caracteres posteriores à raiz em in representam
 *    a subárvore direita.
 * 6. Realiza chamadas recursivas para construir cada subárvore,
 *    utilizando deslocamentos nos ponteiros das strings para
 *    acessar os trechos correspondentes.
 *
 * Retorno:
 * Ponteiro para a raiz da subárvore construída.
 * Retorna NULL caso não seja possível alocar o nó.
 */
Nodo *Buider(char *pre, char *in, int tamanho){
    Nodo *raiz = createTree();
    if(raiz == NULL)return NULL;

    // O primeiro elemento da pré-ordem é a raiz da subárvore.
    raiz->conteudo = pre[0];

    // Localiza a raiz na sequência em ordem.
    int i = 0;
    while(in[i] != pre[0])i++;

    // Constrói a subárvore esquerda, caso existam elementos à esquerda.
    if(i > 0){
        raiz->esq = Buider(pre + 1, in, i);
    }

    // Constrói a subárvore direita, caso existam elementos à direita.
    if(i < tamanho - 1){
        raiz->dir = Buider(pre + i + 1, in + i + 1, tamanho - i - 1);
    }

    return raiz;
}

/*
 * Função: posfixo
 * Objetivo: Percorrer e imprimir os elementos da árvore em pós-ordem.
 *
 * Parâmetro:
 * raiz: ponteiro para a raiz da árvore ou subárvore atual.
 *
 * Funcionamento:
 * Realiza o percurso recursivo seguindo a ordem:
 * 1. Subárvore esquerda.
 * 2. Subárvore direita.
 * 3. Nó atual.
 *
 * Caso-base:
 * Se o ponteiro recebido for NULL, a função encerra a chamada,
 * indicando que não existe nó naquela posição.
 */
void posfixo(Nodo *raiz){
    if(raiz == NULL)return;
    posfixo(raiz->esq);
    posfixo(raiz->dir);
    printf("%c", raiz->conteudo);
}

/*
 * Função: freeTree
 * Objetivo: Liberar toda a memória alocada dinamicamente
 * para os nós da árvore binária.
 *
 * Parâmetro:
 * raiz: ponteiro para a raiz da árvore ou subárvore atual.
 *
 * Funcionamento:
 * Utiliza o percurso em pós-ordem para garantir que os nós
 * filhos sejam liberados antes de seu respectivo nó pai.
 *
 * Ordem de liberação:
 * 1. Subárvore esquerda.
 * 2. Subárvore direita.
 * 3. Nó atual.
 *
 * Caso-base:
 * Se o ponteiro recebido for NULL, não há memória a liberar.
 */
void freeTree(Nodo *raiz) {
    if (raiz == NULL) return;

    freeTree(raiz->esq);
    freeTree(raiz->dir);

    free(raiz);
}

/*
 * Função: main
 * Objetivo: Controlar a leitura das entradas, a reconstrução
 * das árvores, a impressão dos percursos em pós-ordem
 * e a liberação da memória utilizada.
 *
 * Funcionamento:
 * 1. Lê a quantidade de casos de teste.
 * 2. Para cada caso, lê a quantidade de nós da árvore.
 * 3. Aloca memória para armazenar as sequências de entrada.
 * 4. Lê os percursos em pré-ordem e em ordem.
 * 5. Reconstrói a árvore por meio da função Buider.
 * 6. Imprime o percurso em pós-ordem.
 * 7. Libera a memória das strings e dos nós da árvore.
 *
 * Retorno:
 * 0, indicando o encerramento normal do programa.
 */
int main(){
    int c, n;
    char *str1, *str2;

    // Lê a quantidade de casos de teste.
    scanf("%d", &c);

    for(int i = 0; i < c; i++){

        // Lê a quantidade de nós da árvore atual.
        scanf("%d", &n);

        // Aloca memória para as sequências de entrada.
        str1 = (char *)malloc(sizeof(char)*n+1);
        str2 = (char *)malloc(sizeof(char)*n+1);

        // Lê as sequências em pré-ordem e em ordem.
        scanf("%s %s", str1, str2);

        // Garante o encerramento das strings.
        str1[n] = '\0';
        str2[n] = '\0';

        // Reconstrói a árvore binária.
        Nodo *arvore = Buider(str1, str2, n);

        // Imprime o percurso em pós-ordem.
        posfixo(arvore);
        printf("\n");

        // Libera a memória utilizada pelas strings e pela árvore.
        free(str1);
        free(str2);
        freeTree(arvore);
    }

    return 0;
}