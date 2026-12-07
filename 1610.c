/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 06/12/2026
Objetivo    : Implementar um grafo utilizando lista de adjacência e aplicar
              busca em profundidade (DFS) para identificar ciclos.
Dificuldade : Entender os conceitos e a lógica que rege o algoritmo.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>


/* --------------------------------------------------------------------------
   ESTRUTURA DO GRAFO

   Cada vértice possui uma lista encadeada contendo seus vértices vizinhos.

   A estrutura No representa uma aresta direcionada:
   - destino: armazena o índice do vértice de destino.
   - prox: aponta para o próximo nó da lista de adjacência.

   Dessa forma, cada nó representa uma conexão que sai de um vértice.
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
   - N: quantidade de vértices do grafo.

   FUNCIONAMENTO:
   Aloca dinamicamente um vetor com N posições, sendo cada posição o início
   de uma lista encadeada.

   O calloc inicializa todas as posições com NULL, indicando que inicialmente
   nenhum vértice possui arestas.

   RETORNO:
   - Endereço do vetor de listas, caso a alocação seja bem-sucedida.
   - NULL, caso ocorra falha na alocação.
-------------------------------------------------------------------------- */

No **createGraph(int N) {
    No **grafo = (No **)calloc(N, sizeof(No *));

    if (grafo == NULL) return NULL;

    return grafo;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: inserirAresta

   OBJETIVO:
   Inserir uma aresta direcionada A -> B na lista de adjacência do grafo.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - A: vértice de origem.
   - B: vértice de destino.

   FUNCIONAMENTO:
   1. Aloca memória para um novo nó.
   2. Armazena o destino da aresta no novo nó.
   3. Faz o novo nó apontar para o primeiro elemento da lista de A.
   4. Atualiza o início da lista de A para que o novo nó seja seu primeiro
      elemento.

   Os vértices são convertidos para índices começando em zero, por isso
   utilizamos A - 1 e B - 1.

   RETORNO:
   - 1, caso a inserção seja realizada.
   - 0, caso ocorra falha na alocação de memória.
-------------------------------------------------------------------------- */

int inserirAresta(No **grafo, int A, int B) {
    No *novo = (No *)malloc(sizeof(No));

    if (novo == NULL) return 0;

    novo->destino = B - 1;

    // O novo nó aponta para o antigo primeiro elemento da lista.
    novo->prox = grafo[A - 1];

    // O novo nó passa a ser o primeiro elemento da lista de A.
    grafo[A - 1] = novo;

    return 1;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: graphBuilder

   OBJETIVO:
   Ler as M dependências informadas na entrada e construir o grafo.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - M: quantidade de dependências (arestas).
   - N: quantidade de vértices.

   FUNCIONAMENTO:
   Para cada dependência, lê os vértices A e B, representando uma conexão
   direcionada de A para B.

   Após verificar se os índices são válidos, chama inserirAresta para
   armazenar a conexão na lista de adjacência correspondente.

   Como o grafo é direcionado, registra somente A -> B, sem criar a
   conexão inversa B -> A.

   RETORNO:
   - 1, caso todas as dependências sejam lidas e armazenadas.
   - 0, caso ocorra falha na leitura ou na alocação de memória.
-------------------------------------------------------------------------- */

int graphBuilder(No **grafo, int M, int N) {
    int A, B;

    // Percorre todas as M dependências informadas.
    for (int i = 0; i < M; i++) {

        // Lê os vértices de origem e destino.
        if (scanf("%d %d", &A, &B) != 2) return 0;

        // Verifica se os vértices estão dentro dos limites do grafo.
        if (A > 0 && B > 0 && A <= N && B <= N) {

            // Insere a aresta direcionada A -> B.
            if (!inserirAresta(grafo, A, B)) return 0;
        }
    }

    return 1;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: DFS (Depth-First Search)

   OBJETIVO:
   Percorrer o grafo utilizando busca em profundidade e identificar a
   existência de ciclos direcionados.

   PARÂMETROS:
   - vertice: vértice que está sendo explorado.
   - grafo: vetor de listas de adjacência.
   - estado: vetor que registra a situação de cada vértice durante a busca.

   ESTADOS DOS VÉRTICES:
   - 0: vértice ainda não visitado.
   - 1: vértice atualmente em exploração (presente na pilha de recursão).
   - 2: vértice cuja exploração já foi concluída.

   FUNCIONAMENTO:
   1. Marca o vértice atual com estado 1.
   2. Percorre todos os seus vizinhos utilizando a lista de adjacência.
   3. Se encontrar um vizinho com estado 1, significa que existe uma aresta
      apontando para um vértice que ainda está na exploração atual.
      Isso caracteriza um ciclo direcionado.
   4. Se encontrar um vizinho com estado 0, inicia uma nova chamada recursiva
      da DFS para explorá-lo.
   5. Após explorar todos os vizinhos, marca o vértice atual com estado 2.

   RETORNO:
   - 1, caso seja encontrado um ciclo.
   - 0, caso não seja encontrado um ciclo durante essa exploração.
-------------------------------------------------------------------------- */

int DFS(int vertice, No **grafo, int *estado) {

    // Marca o vértice atual como em exploração.
    estado[vertice] = 1;

    // Obtém o primeiro nó da lista de adjacência do vértice atual.
    No *atual = grafo[vertice];

    // Percorre todos os vizinhos do vértice atual.
    while (atual != NULL) {

        // Obtém o índice do vértice de destino da aresta.
        int destino = atual->destino;

        // Se o destino está em exploração, encontramos um ciclo.
        if (estado[destino] == 1) {
            return 1;
        }

        // Se o destino ainda não foi visitado, explora-o recursivamente.
        if (estado[destino] == 0) {
            if (DFS(destino, grafo, estado) == 1) {
                return 1;
            }
        }

        // Avança para o próximo vizinho da lista de adjacência.
        atual = atual->prox;
    }

    // Marca o vértice como totalmente explorado.
    estado[vertice] = 2;

    return 0;
}


/* --------------------------------------------------------------------------
   FUNÇÃO: freeGraph

   OBJETIVO:
   Liberar toda a memória alocada dinamicamente para representar o grafo.

   PARÂMETROS:
   - grafo: vetor de listas de adjacência.
   - N: quantidade de vértices.

   FUNCIONAMENTO:
   1. Percorre cada posição do vetor de listas.
   2. Percorre cada lista encadeada individualmente.
   3. Guarda temporariamente o endereço do nó atual.
   4. Avança para o próximo nó antes de liberar a memória do anterior.
   5. Após liberar todos os nós, libera o próprio vetor de listas.

   Essa função evita que a memória alocada dinamicamente permaneça ocupada
   após o término do processamento do caso de teste.
-------------------------------------------------------------------------- */

void freeGraph(No **grafo, int N) {

    // Verifica se o grafo existe antes de tentar liberar sua memória.
    if (grafo == NULL) return;

    // Percorre todas as listas de adjacência.
    for (int i = 0; i < N; i++) {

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
   construindo os grafos e verificando a existência de ciclos.

   FUNCIONAMENTO:
   1. Lê a quantidade T de casos de teste.
   2. Para cada caso:
      a) Lê a quantidade N de vértices e M de dependências.
      b) Cria o grafo utilizando lista de adjacência.
      c) Aloca e inicializa o vetor de estados.
      d) Lê as dependências e constrói o grafo.
      e) Executa a DFS em todos os vértices ainda não visitados.
      f) Registra se algum ciclo foi encontrado.
      g) Imprime SIM ou NAO, conforme o resultado.
      h) Libera a memória utilizada.

   IMPORTANTE:
   O laço que percorre os vértices garante que a DFS seja iniciada em todos
   os componentes do grafo, inclusive naqueles que não possuem conexão com
   os vértices já explorados.
-------------------------------------------------------------------------- */

int main() {
    int T, M, N;

    // Lê a quantidade de casos de teste.
    scanf("%d", &T);

    // Processa cada caso de teste individualmente.
    for (int i = 0; i < T; i++) {

        // Lê a quantidade de vértices e de dependências.
        scanf("%d %d", &N, &M);

        // Cria o grafo com N listas de adjacência.
        No **grafo = createGraph(N);

        if (grafo == NULL) return 1;

        // Cria o vetor de estados, inicializando todos os vértices com 0.
        int *estado = (int *)calloc(N, sizeof(int));

        if (estado == NULL) {
            freeGraph(grafo, N);
            return 1;
        }

        // Lê as dependências e constrói o grafo.
        if (!graphBuilder(grafo, M, N)) {
            freeGraph(grafo, N);
            free(estado);
            return 1;
        }

        // Variável que indica se foi encontrado algum ciclo.
        int ciclo = 0;

        // Percorre todos os vértices para garantir a exploração do grafo
        // inteiro, incluindo componentes desconectados.
        for (int j = 0; j < N; j++) {

            // Inicia a DFS somente em vértices ainda não visitados.
            if (estado[j] == 0) {

                // Se a DFS encontrar um ciclo, registra o resultado.
                if (DFS(j, grafo, estado) == 1) {
                    ciclo = 1;
                    break;
                }
            }
        }

        // Imprime o resultado do caso de teste.
        if (ciclo == 1) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }

        // Libera a memória utilizada pelo grafo e pelo vetor de estados.
        freeGraph(grafo, N);
        free(estado);
    }

    return 0;
}