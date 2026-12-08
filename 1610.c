/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 06/12/2026
Objetivo    :Implementar um grafo direcionado utilizando lista de adjacência e aplicar
             busca em profundidade (DFS) para identificar a existência de ciclos.
Dificuldades:Compreender a representação de grafos por lista de adjacência,
             a manipulação de ponteiros em listas encadeadas e a lógica
             dos estados da DFS na identificação de ciclos.
Uso de IA :Interpretação do problema, aprendizado dos conceitos de grafos,
           listas de adjacência, ponteiros, alocação dinâmica, busca em profundidade
           (DFS), detecção de ciclos e consulta à linguagem C.
------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

/* --------------------------------------------------------------------------
   LISTA DE ADJACÊNCIA

   Cada vértice do grafo possui uma lista encadeada contendo seus vizinhos,
   ou seja, os vértices para os quais existe uma aresta de saída.

   O vetor do grafo armazenará ponteiros para o primeiro nó de cada lista.
-------------------------------------------------------------------------- */

/*
    Estrutura Nodo:

    Representa um elemento de uma lista de adjacência.

    vertice : armazena o índice do vértice vizinho.
    seg     : aponta para o próximo nó da lista.

    Exemplo:
        Se o vértice 0 possui arestas para os vértices 1, 2 e 3,
        sua lista poderá ser representada assim:

        grafo[0] -> [3] -> [2] -> [1] -> NULL
*/
typedef struct Nodo{
    int vertice;
    struct Nodo *seg;
} Nodo;


/*
    createGraph:

    Cria a estrutura que representa o grafo.

    Como cada vértice possui uma lista de adjacência, precisamos de um vetor
    de ponteiros, em que cada posição representa o início de uma lista.

    vertices : quantidade de vértices do grafo.

    calloc:
        Aloca memória para o vetor e inicializa todas as posições com NULL.
        Isso significa que, inicialmente, todos os vértices possuem listas
        vazias.

    Retorno:
        Ponteiro para o vetor de listas ou NULL caso a alocação falhe.
*/
Nodo **createGraph(int vertices){

    Nodo **graph = (Nodo **)calloc(vertices, sizeof(Nodo *));

    if(graph == NULL)return NULL;

    return graph;
}


/*
    addEdge:

    Adiciona uma aresta direcionada ao grafo.

    verticeOrigem : vértice de onde parte a aresta.
    verticeNovo   : vértice para onde a aresta aponta.

    A inserção é feita no início da lista de adjacência da origem.

    Exemplo:
        Antes:
            grafo[0] -> [2] -> [1] -> NULL

        Inserindo a aresta 0 -> 3:

        1. O novo nó recebe o vértice 3.
        2. O novo nó aponta para o antigo primeiro elemento.
        3. O vetor passa a apontar para o novo nó.

        Depois:
            grafo[0] -> [3] -> [2] -> [1] -> NULL

    Retorno:
        1 se a inserção ocorrer corretamente.
        0 caso a alocação de memória falhe.
*/
int addEdge(Nodo **grafo, int verticeNovo, int verticeOrigem){

    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));

    if(novo == NULL)return 0;

    novo->vertice = verticeNovo;

    /* O novo nó aponta para o antigo início da lista. */
    novo->seg = grafo[verticeOrigem];

    /* Atualiza o início da lista para o novo nó. */
    grafo[verticeOrigem] = novo;

    return 1;
}


/*
    freeGraph:

    Libera toda a memória alocada para o grafo.

    Primeiro, percorre cada lista de adjacência, liberando individualmente
    todos os seus nós.

    Depois, libera o vetor que armazenava os ponteiros para as listas.

    atual : percorre a lista encadeada.
    aux   : guarda o endereço do nó que será liberado.

    É importante avançar atual antes de chamar free(aux), pois precisamos
    acessar o próximo nó antes de liberar a memória do nó atual.
*/
void freeGraph(Nodo **grafo, int vertices){

    if(grafo == NULL)return;

    for(int i = 0; i < vertices; i++){

        Nodo *atual = grafo[i];

        while(atual != NULL){

            Nodo *aux = atual;

            /* Avança para o próximo nó da lista. */
            atual = atual->seg;

            /* Libera o nó anterior. */
            free(aux);
        }
    }

    /* Libera o vetor de listas de adjacência. */
    free(grafo);
}


/*
    graphBuider:

    Constrói o grafo a partir das relações fornecidas pela entrada.

    relacoes : quantidade de arestas que serão inseridas.

    Para cada relação A B, existe uma aresta direcionada de A para B.

    Como os vértices da entrada começam em 1, mas os índices dos vetores
    em C começam em 0, subtraímos 1 de cada vértice.

    Assim:
        A entrada 1 3 representa a aresta 0 -> 2 no programa.

    A chamada addEdge(grafo, B - 1, A - 1) insere B como vizinho de A.

    Retorno:
        1 se todas as arestas forem inseridas.
        0 caso alguma alocação de memória falhe.
*/
int graphBuider(Nodo **grafo, int relacoes){

    for(int i = 0; i < relacoes; i++){

        int A, B;

        scanf("%d %d", &A, &B);

        /* Insere a aresta direcionada A -> B. */
        if(!addEdge(grafo, B - 1, A - 1))
            return 0;
    }

    return 1;
}


/*
    DFS (Depth-First Search):

    Realiza uma busca em profundidade no grafo para identificar ciclos.

    vertice : vértice que está sendo explorado.
    grafo   : lista de adjacência do grafo.
    estados : vetor que registra a situação de cada vértice.

    Cada vértice pode assumir três estados:

        0 -> Não visitado:
             O vértice ainda não foi explorado pela DFS.

        1 -> Em processamento:
             O vértice está sendo explorado e sua chamada ainda está
             presente na pilha de recursão.

        2 -> Processado:
             A exploração do vértice e de seus vizinhos foi concluída.

    DETECÇÃO DE CICLOS:

    Durante a exploração de um vértice, verificamos seus vizinhos.

    Se encontrarmos um vizinho com estado 1, significa que existe uma aresta
    apontando para um vértice que ainda está sendo explorado.

    Isso caracteriza um ciclo direcionado.

    Se o vizinho estiver no estado 0, precisamos explorá-lo recursivamente.

    Se estiver no estado 2, ele já foi completamente processado e não
    representa, por si só, a existência de um ciclo.

    Retorno:
        1 se for encontrado um ciclo.
        0 caso contrário.
*/
int DFS(int vertice, Nodo **grafo, int *estados){

    /* Marca o vértice atual como em processamento. */
    estados[vertice] = 1;

    /*
        Utilizamos um ponteiro auxiliar para percorrer a lista de adjacência.

        Não devemos modificar grafo[vertice], pois ele guarda o início
        permanente da lista.
    */
    Nodo *atual = grafo[vertice];

    /* Percorre todos os vizinhos do vértice atual. */
    while(atual != NULL){

        /*
            Se o vizinho está em processamento, encontramos uma aresta
            que retorna a um vértice da pilha de recursão.

            Portanto, existe um ciclo direcionado.
        */
        if(estados[atual->vertice] == 1)
            return 1;

        /*
            Se o vizinho ainda não foi visitado, iniciamos uma nova
            chamada recursiva da DFS para explorá-lo.
        */
        if(estados[atual->vertice] == 0){

            /*
                Se a chamada recursiva encontrar um ciclo, propagamos
                o resultado para as chamadas anteriores.
            */
            if(DFS(atual->vertice, grafo, estados) == 1)
                return 1;
        }

        /* Avança para o próximo vizinho da lista. */
        atual = atual->seg;
    }

    /*
        Todos os vizinhos foram explorados sem encontrar ciclos.

        Portanto, o vértice atual está completamente processado.
    */
    estados[vertice] = 2;

    return 0;
}


/* --------------------------------------------------------------------------
   FUNÇÃO PRINCIPAL

   Lê os casos de teste, constrói os grafos, executa a DFS e apresenta
   o resultado para cada caso.
-------------------------------------------------------------------------- */

int main(){

    int T, N, M;

    /* Lê a quantidade de casos de teste. */
    scanf("%d", &T);

    for(int i = 0; i < T; i++){

        /* Lê a quantidade de vértices e arestas do caso atual. */
        scanf("%d %d", &N, &M);

        /* Cria o vetor de listas de adjacência. */
        Nodo **grafo = createGraph(N);

        if(grafo == NULL)return 1;

        /*
            Cria o vetor de estados.

            Como utilizamos calloc, todas as posições começam com 0,
            indicando que nenhum vértice foi visitado.
        */
        int *estado = (int *)calloc(N, sizeof(int));

        if(estado == NULL){
            freeGraph(grafo, N);
            return 1;
        }

        /* Constrói o grafo utilizando as M relações da entrada. */
        if(!graphBuider(grafo, M)){
            freeGraph(grafo, N);
            free(estado);
            return 1;
        }

        /*
            V armazena o resultado da busca:

            0 -> Nenhum ciclo encontrado.
            1 -> Ciclo encontrado.
        */
        int V = 0;

        /*
            Percorre todos os vértices do grafo.

            Essa etapa é necessária porque o grafo pode possuir componentes
            desconexas, ou seja, regiões sem ligação entre si.

            Portanto, iniciar a DFS apenas no primeiro vértice não garante
            que todos os ciclos serão encontrados.
        */
        for(int j = 0; j < N; j++){

            /* Só inicia uma DFS se o vértice ainda não foi visitado. */
            if(estado[j] == 0){

                V = DFS(j, grafo, estado);

                /* Interrompe a busca se um ciclo for encontrado. */
                if(V)break;
            }
        }

        /* Apresenta o resultado do caso de teste. */
        V ? printf("SIM\n") : printf("NAO\n");

        /* Libera a memória utilizada pelo caso atual. */
        freeGraph(grafo, N);
        free(estado);
    }

    return 0;
}


/*MATRIZ DE ADJACENCIA

int **createAMatrix(int linhas, int colunas){
    int **matriz = (int **)calloc(linhas, sizeof(int *));
    if(matriz == NULL)return NULL;

    for(int i = 0; i < linhas; i++){
        matriz[i] = (int *)calloc(colunas, sizeof(int));
        if(matriz[i] == NULL){
            for(int j = 0; j < i; j++){
                free(matriz[j]);
            }
            free(matriz);
            return NULL;
        }
    }

    return matriz;
}

void matrixBuider(int e, int **grafo){
    if(e == 0)return;

    int A, B;

    scanf("%d %d", &A, &B);

    grafo[A-1][B-1] = 1;

    matrixBuider(e-1, grafo);
}

void freeMatrix(int **matriz, int linhas){
    if(matriz == NULL)return;

    for(int i = 0; i < linhas; i++){
        free(matriz[i]);
    }

    free(matriz);
}

int DFS(int vertice, int v, int **matriz, int *estados){
    
    estados[vertice] = 1;

    for(int i = 0; i < v; i++){
        if(matriz[vertice][i] == 1){
            
            if(estados[i] == 1)return 1;

            if(estados[i] == 0)
                if(DFS(i, v, matriz, estados) == 1)
                    return 1;
        }
    }

    estados[vertice] = 2;

    return 0;
}

int main(){
    int T, N, M;

    scanf("%d", &T);

    for(int i = 0; i < T; i++){
        scanf("%d %d", &N, &M);

        int **grafo = createAMatrix(N, N);
        if(grafo == NULL)return 1;

        int *estados = (int *)calloc(N, sizeof(int));
        if(estados == NULL)return 1;

        matrixBuider(M, grafo);

        int V = 0;

        for(int j = 0; j < N; j++){
            if(estados[j] == 0){
                V = (DFS(j, N, grafo, estados)) ? 1 : 0;
                if(V)break;
            }
        }

        V ? printf("SIM\n") : printf("NAO\n");

        freeMatrix(grafo, N);
        free(estados);
    }

    return 0;
}*/

