
/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 06/12/2026
Objetivo    : Implementar um grafo utilizando lista de adjacência e aplicar
              busca em profundidade (DFS) para contabilizar as arestas
              percorridas a partir de um vértice inicial.
Dificuldade : Compreender a representação de grafos não direcionados e a
              contagem das arestas descobertas durante a busca recursiva.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

/* --------------------------------------------------------------------------
   LISTA DE ADJACÊNCIA

   Estrutura utilizada para representar o grafo por meio de listas
   encadeadas. Cada vértice possui uma lista contendo seus vizinhos.
-------------------------------------------------------------------------- */

/*
    Estrutura Nodo:

    Representa um elemento de uma lista de adjacência.

    vertice : armazena o índice de um vértice vizinho.
    seg     : ponteiro para o próximo elemento da lista.

    Cada posição do vetor do grafo aponta para o primeiro nó de sua
    respectiva lista de adjacência.
*/
typedef struct Nodo{
    int vertice;
    struct Nodo *seg;
}Nodo;


/*
    createGraph:

    Cria o vetor de listas de adjacência.

    vertices : quantidade de vértices do grafo.

    A função calloc aloca memória para o vetor de ponteiros e inicializa
    todas as posições com NULL, indicando que inicialmente todas as
    listas de adjacência estão vazias.

    Retorno:
        Ponteiro para o vetor de listas ou NULL caso a alocação falhe.
*/
Nodo **createGraph(int vertices){
    Nodo **grafo = (Nodo **)calloc(vertices, sizeof(Nodo *));
    if(grafo == NULL)return NULL;

    return grafo;
}


/*
    addEdge:

    Adiciona uma aresta ao grafo, inserindo um novo nó na lista de
    adjacência do vértice de origem.

    verticeOrigem : vértice de onde parte a ligação.
    verticeNovo   : vértice conectado à origem.

    A inserção ocorre no início da lista:

    1. Aloca memória para um novo nó.
    2. Armazena nele o vértice vizinho.
    3. Faz o novo nó apontar para o antigo primeiro elemento.
    4. Atualiza o início da lista para o novo nó.

    Retorno:
        1 se a inserção ocorrer corretamente.
        0 caso a alocação de memória falhe.
*/
int addEdge(Nodo **grafo, int verticeOrigem, int verticeNovo){
    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if(novo == NULL)return 0;

    novo->vertice = verticeNovo;

    /* Conecta o novo nó ao início atual da lista. */
    novo->seg = grafo[verticeOrigem];

    /* Atualiza o início da lista de adjacência. */
    grafo[verticeOrigem] = novo;

    return 1;
}


/*
    graphBuider:

    Constrói o grafo a partir das arestas fornecidas pela entrada.

    arestas : quantidade de ligações existentes no grafo.

    X e Y representam dois vértices conectados.

    Como o grafo é não direcionado, uma ligação entre X e Y pode ser
    percorrida nos dois sentidos.

    Por isso, cada aresta é inserida duas vezes:

        X -> Y
        Y -> X

    Retorno:
        1 se todas as inserções forem realizadas.
        0 caso alguma alocação de memória falhe.
*/
int graphBuider(Nodo **grafo, int arestas){
    int X, Y;

    for(int i = 0; i < arestas; i++){

        scanf("%d %d", &X, &Y);

        /* Insere a ligação de X para Y. */
        if(!addEdge(grafo, X, Y))return 0;

        /* Insere a mesma ligação no sentido contrário. */
        if(!addEdge(grafo, Y, X))return 0;
    }

    return 1;
}


/*
    freeGraph:

    Libera toda a memória alocada para o grafo.

    Primeiro, percorre cada lista de adjacência, liberando individualmente
    seus nós.

    atual : percorre os elementos da lista.
    aux   : guarda temporariamente o endereço do nó que será liberado.

    É necessário avançar atual antes de liberar aux, pois precisamos
    preservar o acesso ao próximo elemento da lista.

    Depois de liberar todas as listas, libera o próprio vetor do grafo.

    Retorno:
        1 se a estrutura for liberada.
        0 caso o ponteiro do grafo seja NULL.
*/
int freeGraph(Nodo **grafo, int vertices){
    if(grafo == NULL)return 0;

    for(int i = 0; i < vertices; i++){

        Nodo *atual = grafo[i];

        while(atual != NULL){
            Nodo *aux = atual;
            atual = atual->seg;
            free(aux);
        }
    }

    free(grafo);
    return 1;
}


/*
    DFS (Depth-First Search):

    Realiza uma busca em profundidade no grafo, contabilizando quantas
    arestas distintas são descobertas a partir do vértice inicial.

    grafo   : lista de adjacência do grafo.
    vertice : vértice que está sendo explorado.
    estados : vetor que registra a situação de cada vértice.

    ESTADOS DOS VÉRTICES:

        0 -> Não visitado:
             O vértice ainda não foi explorado.

        1 -> Em processamento:
             O vértice está sendo explorado pela DFS.

        2 -> Processado:
             A exploração do vértice foi concluída.

    CONTAGEM:

    A variável cont armazena a quantidade de arestas descobertas durante
    a exploração do vértice atual e de seus descendentes.

    Quando encontramos um vizinho com estado 0, significa que ainda não
    chegamos a ele.

    Nesse caso:
        1. Contamos uma nova aresta, somando 1.
        2. Chamamos recursivamente a DFS para explorar o vizinho.
        3. Somamos também as arestas descobertas pela chamada recursiva.

    A condição estado == 0 impede que uma ligação já percorrida seja
    contabilizada novamente no sentido contrário.

    Como o grafo não possui ciclos, as arestas descobertas pela DFS
    formam uma árvore de busca.

    Retorno:
        Quantidade de arestas distintas descobertas a partir do vértice.
*/
int DFS(Nodo **grafo, int vertice, int *estados){
    int cont = 0;

    /* Marca o vértice atual como em processamento. */
    estados[vertice] = 1;

    /* Ponteiro auxiliar para percorrer a lista de vizinhos. */
    Nodo *atual = grafo[vertice];

    while(atual != NULL){

        /*
            Se o vizinho ainda não foi visitado, encontramos uma nova
            aresta da árvore de busca.

            Somamos 1 pela nova aresta e adicionamos o resultado da
            exploração recursiva do vizinho.
        */
        if(estados[atual->vertice] == 0)
                cont += 1 + DFS(grafo, atual->vertice, estados);

        /* Avança para o próximo vizinho. */
        atual = atual->seg;
    }

    /* Marca o vértice como completamente processado. */
    estados[vertice] = 2;

    /* Retorna a quantidade de arestas descobertas. */
    return cont;
}


/* --------------------------------------------------------------------------
   FUNÇÃO PRINCIPAL

   Lê os casos de teste, constrói os grafos, executa a DFS a partir do
   vértice inicial informado e calcula a quantidade de movimentos.
-------------------------------------------------------------------------- */

int main(){
    int T, N, V, A;

    /* Lê a quantidade de casos de teste. */
    scanf("%d", &T);

    for(int i = 0; i < T; i++){

        /* Lê o vértice inicial do percurso. */
        scanf("%d", &N);

        /* Lê a quantidade de vértices e de arestas. */
        scanf("%d %d", &V, &A);

        /* Cria o grafo com V vértices. */
        Nodo **grafo = createGraph(V);

        /* Cria o vetor de estados, inicialmente preenchido com zeros. */
        int *estados = (int *)calloc(V, sizeof(int));

        /* Verifica se as alocações de memória foram realizadas. */
        if(grafo == NULL || estados == NULL){
            freeGraph(grafo, V);
            free(estados);
            return 1;
        }

        /* Constrói o grafo a partir das A arestas da entrada. */
        if(!graphBuider(grafo, A))return 1;

        /* Inicializa o contador de arestas descobertas. */
        int cont = 0;

        /*
            Inicia a busca em profundidade a partir do vértice N.

            A DFS retorna a quantidade de arestas distintas encontradas
            durante a exploração da componente alcançável a partir dele.
        */
        cont = DFS(grafo, N, estados);

        /*
            Cada aresta descoberta precisa ser percorrida duas vezes:
            uma para alcançar o vértice vizinho e outra para retornar.

            Portanto, a quantidade total de movimentos é o dobro
            da quantidade de arestas descobertas.
        */
        printf("%d\n", cont * 2);

        /* Libera a memória utilizada pelo caso de teste atual. */
        freeGraph(grafo, V);
        free(estados);
    }

    return 0;
}