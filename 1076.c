/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 06/12/2026
Objetivo    : Encontrar o caminho para desenhar um labirinto.
Dificuldade : Entender a estrutura com nodos;
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>


/* --------------------------------------------------------------------------
   ESTRUTURA DO GRAFO

   Cada vértice possui uma lista encadeada contendo suas conexões com outros
   vértices.

   A estrutura No representa uma conexão:
   - destino: armazena o índice do vértice conectado.
   - prox: aponta para o próximo nó da lista encadeada.

   Como o grafo é não direcionado, cada conexão entre A e B será armazenada
   duas vezes:
   - Na lista de A, apontando para B.
   - Na lista de B, apontando para A.
-------------------------------------------------------------------------- */

typedef struct No {
    int destino;
    struct No *prox;
} No;


/* --------------------------------------------------------------------------
   FUNÇÃO: createGraph

   OBJETIVO:
   Criar o vetor de listas de adjacência que representa o grafo.

   PARÂMETRO:
   - V: quantidade de vértices do grafo.

   FUNCIONAMENTO:
   Aloca dinamicamente um vetor com V posições, sendo cada posição o início
   de uma lista encadeada.

   O calloc inicializa todas as posições com NULL, indicando que inicialmente
   nenhum vértice possui conexões armazenadas.

   RETORNO:
   - Endereço do vetor de listas, caso a alocação seja bem-sucedida.
   - NULL, caso ocorra falha na alocação de memória.
-------------------------------------------------------------------------- */

No **createGraph(int V) {
    No **grafo = calloc(V, sizeof(No *));

    if (grafo == NULL) return NULL;

    return grafo;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: inserirDirecionada

   OBJETIVO:
   Inserir uma conexão direcionada entre dois vértices na lista de adjacência.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - origem: vértice de origem da conexão.
   - destino: vértice para o qual a conexão aponta.

   FUNCIONAMENTO:
   1. Aloca memória para um novo nó.
   2. Armazena o vértice de destino no novo nó.
   3. Faz o novo nó apontar para o primeiro elemento da lista da origem.
   4. Atualiza o início da lista para que o novo nó seja seu primeiro elemento.

   RETORNO:
   - 1, caso a inserção seja realizada.
   - 0, caso ocorra falha na alocação de memória.

   OBSERVAÇÃO:
   Esta função insere somente uma direção da conexão. A função inserirAresta
   será responsável por realizar a inserção nas duas direções.
-------------------------------------------------------------------------- */

int inserirDirecionada(No **grafo, int origem, int destino) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) return 0;

    novo->destino = destino;
    novo->prox = grafo[origem];
    grafo[origem] = novo;

    return 1;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: inserirAresta

   OBJETIVO:
   Inserir uma aresta não direcionada entre os vértices A e B.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - A: primeiro vértice da conexão.
   - B: segundo vértice da conexão.

   FUNCIONAMENTO:
   Como o grafo é não direcionado, uma conexão entre A e B permite percorrer
   tanto de A para B quanto de B para A.

   Para representar esse comportamento, são realizadas duas inserções:
   1. A -> B.
   2. B -> A.

   RETORNO:
   - 1, caso as duas inserções sejam realizadas.
   - 0, caso alguma inserção falhe por falta de memória.
-------------------------------------------------------------------------- */

int inserirAresta(No **grafo, int A, int B) {

    // Insere a conexão de A para B.
    if (!inserirDirecionada(grafo, A, B)) return 0;

    // Insere a conexão de B para A.
    if (!inserirDirecionada(grafo, B, A)) return 0;

    return 1;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: graphBuilder

   OBJETIVO:
   Ler as A conexões informadas na entrada e construir o grafo.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - A: quantidade de conexões informadas.

   FUNCIONAMENTO:
   1. Percorre as A conexões utilizando um laço de repetição.
   2. Lê os vértices X e Y de cada conexão.
   3. Chama inserirAresta para armazenar a conexão nas duas direções.

   RETORNO:
   - 1, caso todas as conexões sejam lidas e armazenadas.
   - 0, caso ocorra falha na leitura ou na alocação de memória.
-------------------------------------------------------------------------- */

int graphBuilder(No **grafo, int A) {
    int X, Y;

    for (int i = 0; i < A; i++) {

        // Lê os dois vértices que formam a conexão.
        if (scanf("%d %d", &X, &Y) != 2) return 0;

        // Insere a conexão não direcionada no grafo.
        if (!inserirAresta(grafo, X, Y)) return 0;
    }

    return 1;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: DFS (Depth-First Search)

   OBJETIVO:
   Percorrer o grafo utilizando busca em profundidade e contar quantas
   arestas distintas são utilizadas para alcançar os vértices a partir
   do vértice inicial.

   PARÂMETROS:
   - vertice: vértice que está sendo explorado.
   - grafo: vetor de listas de adjacência.
   - visitado: vetor que registra quais vértices já foram visitados.
   - arestas: ponteiro para a variável que armazena a quantidade de
     arestas percorridas.

   FUNCIONAMENTO:
   1. Marca o vértice atual como visitado.
   2. Obtém o primeiro elemento da lista de adjacência do vértice.
   3. Percorre todos os seus vizinhos.
   4. Verifica se cada vizinho ainda não foi visitado.
   5. Caso não tenha sido visitado:
      a) Incrementa a quantidade de arestas percorridas.
      b) Chama recursivamente a DFS para explorar o vizinho.
   6. Continua até percorrer todos os vizinhos alcançáveis.

   IMPORTANTE:
   A condição visitado[destino] == 0 impede que um vértice já explorado
   seja visitado novamente.

   Como cada aresta não direcionada foi armazenada nas duas listas
   correspondentes, essa verificação evita contar novamente uma conexão
   quando a DFS encontra o caminho de retorno.

   RETORNO:
   A função não possui retorno. A quantidade de arestas é atualizada
   diretamente por meio do ponteiro arestas.
-------------------------------------------------------------------------- */

void DFS(int vertice, No **grafo, int *visitado, int *arestas) {

    // Marca o vértice atual como visitado.
    visitado[vertice] = 1;

    // Obtém o primeiro nó da lista de adjacência do vértice atual.
    No *atual = grafo[vertice];

    // Percorre todos os vizinhos do vértice atual.
    while (atual != NULL) {

        // Obtém o índice do vértice conectado.
        int destino = atual->destino;

        // Verifica se o vértice de destino ainda não foi visitado.
        if (visitado[destino] == 0) {

            // Conta a conexão utilizada para alcançar o novo vértice.
            (*arestas)++;

            // Continua a exploração em profundidade a partir do destino.
            DFS(destino, grafo, visitado, arestas);
        }

        // Avança para o próximo nó da lista de adjacência.
        atual = atual->prox;
    }
}


/* --------------------------------------------------------------------------
   FUNÇÃO: freeGraph

   OBJETIVO:
   Liberar toda a memória alocada dinamicamente para representar o grafo.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - V: quantidade de vértices.

   FUNCIONAMENTO:
   1. Percorre todas as posições do vetor de listas.
   2. Percorre cada lista encadeada individualmente.
   3. Guarda temporariamente o endereço do nó atual.
   4. Avança para o próximo nó.
   5. Libera a memória do nó anterior.
   6. Após liberar todos os nós, libera o próprio vetor de listas.

   A variável temp permite liberar o nó atual sem perder o acesso ao
   próximo elemento da lista.
-------------------------------------------------------------------------- */

void freeGraph(No **grafo, int V) {

    // Verifica se o grafo existe antes de liberar sua memória.
    if (grafo == NULL) return;

    // Percorre todas as listas de adjacência.
    for (int i = 0; i < V; i++) {

        No *atual = grafo[i];

        // Percorre e libera todos os nós da lista atual.
        while (atual != NULL) {

            // Guarda o endereço do nó que será liberado.
            No *temp = atual;

            // Avança para o próximo nó antes de liberar o atual.
            atual = atual->prox;

            free(temp);
        }
    }

    // Libera o vetor que armazenava os inícios das listas.
    free(grafo);
}


/* --------------------------------------------------------------------------
   FUNÇÃO PRINCIPAL: main

   OBJETIVO:
   Controlar a execução do programa, processando todos os casos de teste,
   construindo os grafos e calculando a quantidade de movimentos necessários.

   FUNCIONAMENTO:
   1. Lê a quantidade T de casos de teste.
   2. Para cada caso:
      a) Lê o vértice inicial.
      b) Lê a quantidade V de vértices e A de conexões.
      c) Cria o grafo utilizando lista de adjacência.
      d) Aloca e inicializa o vetor de vértices visitados.
      e) Lê as conexões e constrói o grafo.
      f) Inicia a DFS a partir do vértice informado.
      g) Obtém a quantidade de arestas percorridas.
      h) Multiplica essa quantidade por dois para considerar a ida e a volta.
      i) Imprime o resultado.
      j) Libera a memória utilizada.

   IMPORTANTE:
   A DFS parte exclusivamente do vértice inicial informado. Portanto, são
   contabilizadas somente as conexões alcançáveis a partir dele.

   Como o labirinto não possui ciclos, cada nova visita a um vértice
   representa a descoberta de uma nova aresta da árvore de busca.
-------------------------------------------------------------------------- */

int main() {
    int T, inicio, V, A;

    // Lê a quantidade de casos de teste.
    scanf("%d", &T);

    // Processa cada caso de teste individualmente.
    for (int i = 0; i < T; i++) {

        // Lê o vértice inicial da exploração.
        scanf("%d", &inicio);

        // Lê a quantidade de vértices e de conexões.
        scanf("%d %d", &V, &A);

        // Cria o grafo com V listas de adjacência.
        No **grafo = createGraph(V);

        if (grafo == NULL) return 1;

        // Cria o vetor de vértices visitados, inicializando todos com 0.
        int *visitado = calloc(V, sizeof(int));

        if (visitado == NULL) {
            freeGraph(grafo, V);
            return 1;
        }

        // Lê as conexões e constrói o grafo.
        if (!graphBuilder(grafo, A)) {
            freeGraph(grafo, V);
            free(visitado);
            return 1;
        }

        // Armazena a quantidade de arestas percorridas pela DFS.
        int arestas = 0;

        // Inicia a busca em profundidade a partir do vértice inicial.
        DFS(inicio, grafo, visitado, &arestas);

        // Cada segmento precisa ser percorrido na ida e na volta.
        // Por isso, multiplicamos a quantidade de arestas por dois.
        printf("%d\n", arestas * 2);

        // Libera a memória utilizada pelo grafo e pelo vetor de visitados.
        freeGraph(grafo, V);
        free(visitado);
    }

    return 0;
}