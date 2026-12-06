/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 06/12/2026
Objetivo    : Criar função de percurso por nível em árvore binária de busca.
Dificuldade : Logica de saída (Espaços do beecrowd) e busca por nivel.
Uso de IA   : Interpretação do problema, consulta de linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>  // Biblioteca para operações de entrada e saída, como scanf e printf.
#include <stdlib.h> // Biblioteca para alocação e liberação dinâmica de memória.

/*
 * Estrutura que representa um nó da Árvore Binária de Busca (ABB).
 *
 * conteudo: armazena o valor inteiro do nó.
 * pai: ponteiro para o nó pai.
 * esq: ponteiro para o filho esquerdo.
 * dir: ponteiro para o filho direito.
 */
typedef struct NodoTree{
    int conteudo;
    struct NodoTree *pai;
    struct NodoTree *esq;
    struct NodoTree *dir;
} NodoTree;

/*
 * Estrutura que representa um elemento da lista encadeada utilizada
 * para implementar a fila do percurso por nível.
 *
 * conteudo: guarda um ponteiro para um nó da árvore.
 * prox: aponta para o próximo elemento da fila.
 */
typedef struct NodoList{
    NodoTree *conteudo;
    struct NodoList *prox;
} NodoList;

/*
 * Insere um novo valor na Árvore Binária de Busca.
 *
 * raiz: endereço do ponteiro que aponta para a raiz ou para um filho.
 * pai: ponteiro para o nó que será o pai do novo elemento.
 * conteudo: valor inteiro que será inserido.
 *
 * A inserção é recursiva:
 * - Valores menores que o nó atual são inseridos à esquerda.
 * - Valores maiores que o nó atual são inseridos à direita.
 * - Se a posição estiver vazia (NULL), um novo nó é criado.
 */
void addToTree(NodoTree **raiz, NodoTree *pai, int conteudo){
    // Verifica se a posição atual da árvore está vazia.
    if(*raiz == NULL){
        // Aloca dinamicamente memória para um novo nó da árvore.
        NodoTree *novo = (NodoTree *)malloc(sizeof(NodoTree));
        if(novo == NULL) return;

        // Inicializa os campos do novo nó.
        novo->conteudo = conteudo;
        novo->pai = pai;
        novo->esq = NULL;
        novo->dir = NULL;

        // Faz o ponteiro recebido apontar para o novo nó.
        *raiz = novo;
    }

    // Se o valor for menor que o conteúdo do nó atual,
    // continua a inserção pela subárvore esquerda.
    if(conteudo < (*raiz)->conteudo){
        addToTree(&(*raiz)->esq, *raiz, conteudo);
    }
    // Se o valor for maior que o conteúdo do nó atual,
    // continua a inserção pela subárvore direita.
    else if(conteudo > (*raiz)->conteudo){
        addToTree(&(*raiz)->dir, *raiz, conteudo);
    }
}

/*
 * Cria a cabeça da lista encadeada que será utilizada como fila.
 *
 * A cabeça é um elemento fictício (sentinela), ou seja,
 * não armazena um nó válido da árvore.
 *
 * Retorna:
 * - Ponteiro para a cabeça criada.
 * - NULL caso a alocação de memória falhe.
 */
NodoList *createList(){
    // Aloca memória para o elemento que representa a cabeça da fila.
    NodoList *cabeca = (NodoList *)malloc(sizeof(NodoList));
    if(cabeca == NULL)return NULL;

    // Inicializa a cabeça sem conteúdo e sem próximo elemento.
    cabeca->conteudo = NULL;
    cabeca->prox = NULL;

    return cabeca;
}

/*
 * Adiciona um elemento ao final da fila.
 *
 * cabeca: ponteiro para a cabeça fictícia da fila.
 * conteudo: ponteiro para o nó da árvore que será armazenado.
 *
 * A função percorre a lista até encontrar seu último elemento
 * e conecta o novo elemento ao final.
 */
void addFromQueue(NodoList *cabeca, NodoTree *conteudo){
    // Verifica se a cabeça da fila é válida.
    if(cabeca == NULL) return;

    // Aloca memória para um novo elemento da fila.
    NodoList *novo = (NodoList *)malloc(sizeof(NodoList));
    if(novo == NULL) return;

    // Inicializa o novo elemento.
    novo->conteudo = conteudo;
    novo->prox = NULL;

    // Percorre a lista até encontrar o último elemento.
    while(cabeca->prox != NULL){
        cabeca = cabeca->prox;
    }

    // Conecta o novo elemento ao final da fila.
    cabeca->prox = novo;
}

/*
 * Remove o primeiro elemento válido da fila.
 *
 * cabeca: ponteiro para a cabeça fictícia da fila.
 *
 * A cabeça é preservada. Apenas o elemento seguinte a ela
 * é removido e sua memória é liberada.
 */
void removeFromQueue(NodoList *cabeca){
    // Verifica se a fila existe e se possui elementos.
    if(cabeca == NULL || cabeca->prox == NULL) return;

    // Guarda o endereço do primeiro elemento válido.
    NodoList *remover = cabeca->prox;

    // Faz a cabeça apontar para o segundo elemento da fila.
    cabeca->prox = remover->prox;

    // Libera a memória do elemento removido.
    free(remover);
}

/*
 * Verifica se a fila possui elementos.
 *
 * Retorna:
 * - 1 se a fila não estiver vazia.
 * - 0 se a fila estiver vazia ou se a cabeça for NULL.
 */
int filaNaoVazia(NodoList *cabeca){
    return (cabeca != NULL && cabeca->prox != NULL);
}

/*
 * Realiza o percurso da árvore por nível (largura).
 *
 * O algoritmo utiliza uma fila para controlar a ordem de visita
 * dos nós da árvore.
 *
 * Funcionamento:
 * 1. Insere a raiz na fila.
 * 2. Retira o primeiro elemento da fila.
 * 3. Imprime o conteúdo do nó retirado.
 * 4. Insere seu filho esquerdo, caso exista.
 * 5. Insere seu filho direito, caso exista.
 * 6. Repete o processo até a fila ficar vazia.
 *
 * A variável primeiro controla os espaços na impressão,
 * evitando espaços antes do primeiro número e depois do último.
 */
void percursoPorNivel(NodoTree *raiz){
    // Se a árvore estiver vazia, não há elementos para percorrer.
    if(raiz == NULL)return;

    // Cria a fila que armazenará os ponteiros para os nós da árvore.
    NodoList *fila = createList();
    if(fila == NULL)return;

    // Indica se o primeiro elemento já foi impresso.
    // 1: nenhum elemento foi impresso.
    // 0: pelo menos um elemento já foi impresso.
    int primeiro = 1;

    // Insere a raiz da árvore na fila.
    addFromQueue(fila, raiz);

    // Continua o percurso enquanto houver elementos na fila.
    while(filaNaoVazia(fila)){
        // Obtém o nó da árvore armazenado no primeiro elemento válido.
        NodoTree *atual = fila->prox->conteudo;

        // Se não for o primeiro elemento impresso, adiciona um espaço.
        if(!primeiro) printf(" ");

        // Imprime o conteúdo do nó atual.
        printf("%d", atual->conteudo);

        // Indica que já ocorreu uma impressão.
        primeiro = 0;

        // Remove da fila o elemento que acabou de ser processado.
        removeFromQueue(fila);

        // Se o nó atual possuir filho esquerdo, adiciona-o à fila.
        if(atual->esq != NULL){
            addFromQueue(fila, atual->esq);
        }

        // Se o nó atual possuir filho direito, adiciona-o à fila.
        if(atual->dir != NULL){
            addFromQueue(fila, atual->dir);
        }
    }

    // Libera a memória utilizada pela cabeça fictícia da fila.
    free(fila);
}

/*
 * Libera toda a memória alocada para a árvore.
 *
 * O percurso é feito em pós-ordem:
 * 1. Libera a subárvore esquerda.
 * 2. Libera a subárvore direita.
 * 3. Libera o próprio nó.
 *
 * Dessa forma, os filhos são liberados antes de seus respectivos pais.
 */
void freeTree(NodoTree *raiz){
    // Caso-base: se o nó for NULL, não existe memória para liberar.
    if(raiz == NULL)return;

    // Libera recursivamente a subárvore esquerda.
    freeTree(raiz->esq);

    // Libera recursivamente a subárvore direita.
    freeTree(raiz->dir);

    // Libera a memória do nó atual.
    free(raiz);
}

/*
 * Função principal do programa.
 *
 * Recebe a quantidade de casos de teste.
 * Para cada caso:
 * 1. Cria uma árvore inicialmente vazia.
 * 2. Lê a quantidade de elementos.
 * 3. Lê e insere os valores na árvore.
 * 4. Imprime a identificação do caso.
 * 5. Executa o percurso por nível.
 * 6. Libera a memória da árvore.
 */
int main(){
    // c: quantidade de casos de teste.
    // n: quantidade de nós da árvore do caso atual.
    // conteudo: valor que será inserido na árvore.
    int c, n, conteudo;

    // Lê a quantidade de casos de teste.
    scanf("%d", &c);

    // Executa cada caso de teste.
    for(int i = 0; i < c; i++){
        // Inicializa a raiz da árvore como NULL.
        NodoTree *raiz = NULL;

        // Lê a quantidade de elementos da árvore atual.
        scanf("%d", &n);

        // Lê e insere os elementos na árvore.
        for(int j = 0; j < n; j++){
            scanf("%d", &conteudo);
            addToTree(&raiz, NULL, conteudo);
        }

        // Imprime a identificação do caso atual.
        // i + 1 faz a numeração começar em 1.
        printf("Case %d:\n", i + 1);

        // Executa o percurso por nível e imprime os valores.
        percursoPorNivel(raiz);

        // Finaliza a linha do percurso e deixa uma linha em branco
        // para separar este caso de teste do próximo.
        printf("\n\n");

        // Libera toda a memória ocupada pela árvore atual.
        freeTree(raiz);
    }

    return 0;
}