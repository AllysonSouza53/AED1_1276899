/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 05/12/2026
Objetivo    : Criar arvore e imprimir em formatos pos, pre e infixos
Dificuldade : Entendimento da saída.
Uso de IA   : Interpretação do problema, consulta de linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

/*
 * Estrutura Nodo:
 * Representa um nó da árvore binária de busca.
 *
 * conteudo: armazena o valor inteiro associado ao nó.
 * pai     : ponteiro para o nó pai.
 * esq     : ponteiro para o filho esquerdo.
 * dir     : ponteiro para o filho direito.
 */
typedef struct Nodo{
    int conteudo;
    struct Nodo *pai;
    struct Nodo *esq;
    struct Nodo *dir;
}Nodo;

/*
 * Função: createTree
 * Objetivo: Alocar dinamicamente a memória necessária para
 * a criação do nó raiz da árvore.
 *
 * Funcionamento:
 * 1. Solicita memória para armazenar um Nodo.
 * 2. Verifica se a alocação foi realizada corretamente.
 * 3. Inicializa os ponteiros pai, esq e dir com NULL.
 *
 * Retorno:
 * - Ponteiro para o nó criado, caso a alocação seja bem-sucedida.
 * - NULL, caso ocorra uma falha na alocação.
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
 * Função: addToTree
 * Objetivo: Inserir um novo elemento na árvore binária de busca,
 * respeitando a propriedade de ordenação da estrutura.
 *
 * Parâmetros:
 * raiz     : ponteiro para a raiz da árvore.
 * conteudo : valor inteiro que será inserido.
 *
 * Funcionamento:
 * 1. Verifica se a árvore recebida existe.
 * 2. Aloca memória para o novo nó.
 * 3. Inicializa o conteúdo e os ponteiros dos filhos do novo nó.
 * 4. Percorre a árvore a partir da raiz, comparando o valor
 *    a ser inserido com o conteúdo dos nós visitados.
 * 5. Se o valor for maior ou igual ao nó atual, avança para a direita.
 * 6. Caso contrário, avança para a esquerda.
 * 7. Quando encontra uma posição vazia, insere o novo nó.
 * 8. Define o ponteiro pai do novo nó.
 *
 * Propriedade da árvore binária de busca:
 * - Valores menores ficam à esquerda.
 * - Valores maiores ou iguais ficam à direita.
 *
 * Retorno:
 * - 1, caso a inserção seja realizada com sucesso.
 * - 0, caso a árvore seja NULL ou ocorra falha na alocação.
 */
int addToTree(Nodo *raiz, int conteudo){
    if(raiz == NULL)return 0;

    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if(novo == NULL)return 0;

    novo->conteudo = conteudo;
    novo->esq = NULL;
    novo->dir = NULL;

    // Ponteiro auxiliar utilizado para percorrer a árvore.
    Nodo *p = raiz;

    // Percorre a árvore até encontrar uma posição vazia.
    while(1){
        if(conteudo >= p->conteudo){

            // Avança para a subárvore direita.
            raiz = p;
            p = p->dir;

            // Se a posição estiver vazia, insere o novo nó à direita.
            if(p == NULL){
                raiz->dir = novo;
                break;
            }
        }
        else{

            // Avança para a subárvore esquerda.
            raiz = p;
            p = p->esq;

            // Se a posição estiver vazia, insere o novo nó à esquerda.
            if(p == NULL){
                raiz->esq = novo;
                break;
            }
        }

    }

    // Estabelece a ligação entre o novo nó e seu respectivo pai.
    novo->pai = raiz;

    return 1;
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
 * Se o ponteiro recebido for NULL, encerra a chamada recursiva,
 * pois não existe nó naquela posição.
 */
void posfixo(Nodo *raiz){
    if(raiz == NULL)return;
    posfixo(raiz->esq);
    posfixo(raiz->dir);
    printf(" %d", raiz->conteudo);
}

/*
 * Função: infixo
 * Objetivo: Percorrer e imprimir os elementos da árvore em ordem simétrica.
 *
 * Parâmetro:
 * raiz: ponteiro para a raiz da árvore ou subárvore atual.
 *
 * Funcionamento:
 * Realiza o percurso recursivo seguindo a ordem:
 * 1. Subárvore esquerda.
 * 2. Nó atual.
 * 3. Subárvore direita.
 *
 * Em uma árvore binária de busca, esse percurso apresenta
 * os valores em ordem não decrescente.
 *
 * Caso-base:
 * Se o ponteiro recebido for NULL, encerra a chamada recursiva.
 */
void infixo(Nodo *raiz){
    if(raiz == NULL)return;
    infixo(raiz->esq);
    printf(" %d", raiz->conteudo);
    infixo(raiz->dir);
}

/*
 * Função: prefixo
 * Objetivo: Percorrer e imprimir os elementos da árvore em pré-ordem.
 *
 * Parâmetro:
 * raiz: ponteiro para a raiz da árvore ou subárvore atual.
 *
 * Funcionamento:
 * Realiza o percurso recursivo seguindo a ordem:
 * 1. Nó atual.
 * 2. Subárvore esquerda.
 * 3. Subárvore direita.
 *
 * Caso-base:
 * Se o ponteiro recebido for NULL, encerra a chamada recursiva.
 */
void prefixo(Nodo *raiz){
    if(raiz == NULL)return;
    printf(" %d", raiz->conteudo);
    prefixo(raiz->esq);
    prefixo(raiz->dir);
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
 * Utiliza o percurso em pós-ordem para liberar os nós,
 * garantindo que os filhos sejam liberados antes do pai.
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
 * Objetivo: Controlar a leitura dos casos de teste, a construção
 * das árvores binárias de busca, a impressão dos três percursos
 * e a liberação da memória utilizada.
 *
 * Funcionamento:
 * 1. Lê a quantidade de casos de teste.
 * 2. Para cada caso, cria uma nova árvore.
 * 3. Lê a quantidade de elementos que serão inseridos.
 * 4. Lê os valores e insere cada um na árvore.
 * 5. Imprime o identificador do caso de teste.
 * 6. Executa e imprime os percursos em pré-ordem, em ordem
 *    e pós-ordem, respectivamente.
 * 7. Libera toda a memória alocada para a árvore.
 *
 * Retorno:
 * 0, indicando o encerramento normal do programa.
 */
int main(){

    int c, n, conteudo;

    // Lê a quantidade de casos de teste.
    scanf("%d", &c);

    for(int i = 0; i < c; i++){

        // Cria a árvore do caso de teste atual.
        Nodo *raiz = createTree();
        if(raiz == NULL)return 1;

        // Lê a quantidade de elementos da árvore.
        scanf("%d", &n);

        // Lê e insere os elementos na árvore.
        for(int j = 0; j < n; j++){

            scanf("%d", &conteudo);

            // O primeiro elemento é definido diretamente como raiz.
            if(j==0)raiz->conteudo = conteudo;

            // Os demais elementos são inseridos pela função addToTree.
            else if(!addToTree(raiz, conteudo))return 1;
        }

        // Identificação do caso de teste.
        printf("Case %d:\n", i+1);

        // Impressão do percurso em pré-ordem.
        printf("Pre.:");
        prefixo(raiz);

        // Impressão do percurso em ordem.
        printf("\nIn..:");
        infixo(raiz);

        // Impressão do percurso em pós-ordem.
        printf("\nPost:");
        posfixo(raiz);

        // Finaliza a saída do caso de teste.
        printf("\n\n");

        // Libera a memória alocada para a árvore.
        freeTree(raiz);
    }

    return 0;
}