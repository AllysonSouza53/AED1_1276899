/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 07/12/2026
Objetivo    : Reconstruir árvore a partir de prefixo e infixo e imprimir em posfixo
Dificuldade : Recursão do Builder e construção de sua lógica.
Uso de IA   : Interpretação do problema, consulta de linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>  // Biblioteca para entrada e saída de dados (scanf e printf).
#include <stdlib.h> // Biblioteca para alocação e liberação de memória (malloc e free).
#include <string.h> // Biblioteca para manipulação de strings (strlen).

// Estrutura que representa um nó da árvore binária.
typedef struct Nodo{
    char conteudo;       // Caractere armazenado no nó.
    struct Nodo *pai;   // Ponteiro para o nó pai.
    struct Nodo *esq;   // Ponteiro para o filho esquerdo.
    struct Nodo *dir;   // Ponteiro para o filho direito.
}Nodo;

// Função responsável por criar e inicializar um novo nó.
// Recebe o endereço do nó pai e o caractere que será armazenado.
// Retorna o endereço do novo nó criado.
Nodo *addToTree(Nodo *pai, char conteudo){

    // Solicita dinamicamente memória suficiente para armazenar um Nodo.
    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));

    // Verifica se a alocação de memória falhou.
    if(novo == NULL)return NULL;

    // Define o endereço do nó pai.
    novo->pai = pai;

    // Inicializa os ponteiros dos filhos como NULL,
    // indicando que o novo nó ainda não possui filhos.
    novo->dir = NULL;
    novo->esq = NULL;

    // Armazena o caractere recebido no campo conteudo.
    novo->conteudo = conteudo;

    // Retorna o endereço do nó criado.
    return novo;
}

// Função recursiva responsável por reconstruir a árvore binária.
// inicio: primeira posição do intervalo atual em inFixo.
// final: última posição do intervalo atual em inFixo.
// indice: ponteiro para o índice compartilhado de preFixo.
// preFixo: sequência percorrida em pré-ordem (raiz, esquerda, direita).
// inFixo: sequência percorrida em ordem simétrica (esquerda, raiz, direita).
// pai: endereço do nó que será pai da raiz atual.
Nodo *buildTree(int inicio, int final, int *indice, char *preFixo, char *inFixo, Nodo *pai) {

    // CASO-BASE:
    // Se inicio for maior que final, o intervalo está vazio.
    // Portanto, não existe nó para construir nesse trecho.
    if(inicio > final)
        return NULL;

    // Na pré-ordem, o primeiro elemento disponível é sempre a raiz
    // da subárvore que estamos construindo.
    // *indice acessa o valor armazenado no endereço recebido.
    char conteudo = preFixo[*indice];

    // Avança o índice para que a próxima chamada recursiva
    // utilize o próximo caractere da sequência pré-ordem.
    (*indice)++;

    // Cria o nó correspondente ao caractere identificado.
    // pai define quem será o seu nó pai.
    Nodo *raizAtual = addToTree(pai, conteudo);

    // Se não foi possível alocar memória para o nó, interrompe
    // a construção desse trecho.
    if(raizAtual == NULL)return NULL;

    // Inicializa a posição de busca no começo do intervalo atual.
    int pos = inicio;

    // Procura o caractere da raiz atual na sequência em ordem.
    // A busca acontece somente dentro do intervalo delimitado
    // por inicio e final.
    while( pos <= final && inFixo[pos] != conteudo){
        pos++;
    }

    // CONSTRUÇÃO DA SUBÁRVORE ESQUERDA:
    // Na sequência em ordem, todos os elementos anteriores à raiz
    // pertencem à subárvore esquerda.
    //
    // O intervalo esquerdo vai de inicio até pos - 1.
    // A chamada recursiva retorna o endereço da raiz dessa subárvore,
    // que será armazenado no ponteiro esq.
    //
    // raizAtual é passado como pai dos nós dessa subárvore.
    raizAtual->esq = buildTree(inicio, (pos - 1), indice, preFixo, inFixo, raizAtual);

    // CONSTRUÇÃO DA SUBÁRVORE DIREITA:
    // Na sequência em ordem, todos os elementos posteriores à raiz
    // pertencem à subárvore direita.
    //
    // O intervalo direito vai de pos + 1 até final.
    // A chamada recursiva retorna o endereço da raiz dessa subárvore,
    // que será armazenado no ponteiro dir.
    //
    // A construção da esquerda acontece primeiro porque a pré-ordem
    // apresenta a raiz, depois a subárvore esquerda e, por último,
    // a subárvore direita.
    raizAtual->dir = buildTree((pos+1), final, indice, preFixo, inFixo, raizAtual);

    // Retorna o endereço da raiz do trecho construído.
    // Esse endereço será utilizado pela chamada anterior para
    // conectar essa subárvore à árvore principal.
    return raizAtual;
}

// Função responsável por liberar toda a memória ocupada pela árvore.
// Percorre os nós recursivamente antes de liberar cada um.
void freeTree(Nodo *raiz){

    // CASO-BASE:
    // Se o ponteiro for NULL, não existe nó para liberar.
    if(raiz == NULL)return;

    // Libera primeiro toda a subárvore esquerda.
    freeTree(raiz->esq);

    // Depois libera toda a subárvore direita.
    freeTree(raiz->dir);

    // Após liberar os filhos, libera o próprio nó.
    free(raiz);
}

// Função responsável por imprimir a árvore em pós-ordem.
// A ordem de visita é: esquerda, direita e raiz.
void posFixo(Nodo *raiz){

    // CASO-BASE:
    // Se o nó não existe, encerra essa chamada recursiva.
    if(raiz == NULL)
        return;

    // Percorre e imprime primeiro a subárvore esquerda.
    posFixo(raiz->esq);

    // Percorre e imprime depois a subárvore direita.
    posFixo(raiz->dir);

    // Por último, imprime o conteúdo do nó atual.
    printf("%c", raiz->conteudo);
}

int main(){

    // Vetores para armazenar as sequências de entrada.
    // Cada vetor possui 27 posições:
    // até 26 caracteres e mais um caractere '\0' de encerramento.
    char pre[27], in[27];

    // Lê os pares de sequências enquanto houver dados disponíveis.
    // %26s limita a leitura a 26 caracteres, evitando ultrapassar
    // o espaço reservado nos vetores.
    while(scanf("%26s %26s", pre, in) == 2){

        // Inicializa o índice da pré-ordem na primeira posição.
        // Será compartilhado pelas chamadas recursivas.
        int indice = 0;

        // Reconstrói a árvore binária.
        // O intervalo inicial compreende toda a sequência inFixo:
        // começa na posição 0 e termina em strlen(in) - 1.
        //
        // &indice passa o endereço da variável para que todas
        // as chamadas recursivas compartilhem o mesmo índice.
        //
        // NULL indica que a raiz inicial não possui nó pai.
        Nodo *raiz = buildTree(0, strlen(in) - 1, &indice, pre, in, NULL);

        // Percorre a árvore em pós-ordem e imprime o resultado.
        posFixo(raiz);

        // Quebra de linha após cada caso de teste.
        printf("\n");

        // Libera toda a memória dinamicamente alocada para a árvore.
        freeTree(raiz);

    }

    // Encerra o programa indicando execução bem-sucedida.
    return 0;
}