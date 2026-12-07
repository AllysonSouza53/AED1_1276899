/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 06/12/2026
Objetivo    : Implementar grafo, busca em profundidade(DFS) e indentificar 
              componentes conectadas.
Dificuldade : entender os conceitos e a lógica que rege.
Uso de IA   : Interpretação do problema,aprendizado de conceitos, consulta de 
              linguagem e documentação
-------------------------------------------------------------------------- */

#include <stdio.h>

// Constrói recursivamente a matriz de adjacência do grafo.
// e representa a quantidade de arestas que ainda precisam ser lidas.
void matrizBuider(int e, int matriz[26][26]){

    // Condição de parada da recursão: todas as arestas foram lidas.
    if(e == 0)return;

    // Variáveis que armazenam os dois vértices de uma aresta.
    char a, b;

    // Lê os dois vértices da aresta, ignorando espaços e quebras de linha.
    scanf(" %c %c", &a, &b);

    // Registra a conexão entre os vértices na matriz de adjacência.
    // A subtração de 'a' converte cada letra em um índice de 0 a 25.
    matriz[a - 'a'][b - 'a'] = 1;

    // Como o grafo é não direcionado, registra também a conexão inversa.
    matriz[b - 'a'][a - 'a'] = 1;

    // Chama recursivamente a função para ler a próxima aresta.
    matrizBuider(e - 1, matriz);

}

// Realiza uma Busca em Profundidade (DFS) para identificar
// todos os vértices pertencentes ao mesmo componente conexo.
// vertice: vértice atual;
// v: quantidade de vértices;
// matriz: matriz de adjacência;
// visitados: vetor que armazena o identificador do componente;
// componente: identificador do componente conexo atual.
void DFS(int vertice, int v, int matriz[26][26], int visitados[26], int componente){

    // Marca o vértice atual com o identificador do componente.
    // Valores diferentes de zero indicam que o vértice já foi visitado.
    visitados[vertice] = componente;

    // Percorre todos os vértices possíveis para verificar suas conexões.
    for(int i = 0; i < v; i++){

        // Verifica se existe uma aresta entre o vértice atual e i
        // e se o vértice i ainda não foi visitado.
        if(matriz[vertice][i] == 1 && visitados[i] == 0)

            // Continua a busca em profundidade a partir do vizinho.
            // O mesmo identificador é passado porque ambos pertencem
            // ao mesmo componente conexo.
            DFS(i,v,matriz,visitados, componente);
    }
}

// Imprime os componentes conexos encontrados e seus respectivos vértices.
// componentes: quantidade total de componentes;
// v: quantidade de vértices;
// caso: número do caso de teste;
// visitados: vetor que identifica o componente de cada vértice.
void printData(int componentes,int v, int caso, int visitados[26]){

    // Imprime a identificação do caso de teste.
    printf("Case #%d:", caso);

    // Percorre os identificadores dos componentes.
    // O índice zero não corresponde a um componente real.
    // Ele é percorrido, mas não contém vértices visitados.
    for(int i = 0; i <= componentes; i++){

        // Percorre todos os vértices em ordem alfabética.
        for(int j = 0; j < v; j++){

            // Verifica se o vértice atual pertence ao componente i.
            if(visitados[j] == i){

                // Converte o índice numérico novamente em uma letra
                // e imprime o vértice seguido de uma vírgula.
                printf("%c,", j + 'a');
            }

        }

        // Finaliza a linha correspondente ao componente.
        printf("\n");
    }

    // Imprime a quantidade total de componentes conexos.
    // Os dois caracteres \n adicionais deixam uma linha em branco
    // entre os casos de teste.
    printf("%d connected components\n\n", componentes);
}

int main(){

    // n: quantidade de casos de teste;
    // v: quantidade de vértices;
    // e: quantidade de arestas.
    int n, v, e;

    // Lê a quantidade de casos de teste.
    scanf("%d", &n);

    // Executa o processamento de cada caso de teste.
    for(int i = 0; i < n; i++){

        // Inicializa a matriz de adjacência com zeros,
        // indicando que inicialmente não existem conexões.
        //
        // Inicializa o vetor de visitados com zeros,
        // indicando que nenhum vértice foi visitado.
        //
        // cont armazena a quantidade de componentes encontrados.
        int grafo[26][26]={0}, visitados[26]={0}, cont = 0;

        // Lê a quantidade de vértices e arestas do caso atual.
        scanf("%d %d", &v, &e);

        // Constrói a matriz de adjacência a partir das arestas lidas.
        matrizBuider(e, grafo);

        // Percorre todos os vértices do grafo.
        for(int j = 0; j < v; j++){

            // Se o vértice ainda não foi visitado,
            // significa que encontramos um novo componente conexo.
            if(visitados[j] == 0){

                // Incrementa o contador e atribui um novo identificador
                // ao componente conexo que será explorado.
                cont++;

                // Executa a DFS para encontrar todos os vértices
                // pertencentes ao novo componente.
                DFS(j, v, grafo, visitados, cont);
            }
        }

        // Imprime os componentes conexos e a quantidade total encontrada.
        printData(cont, v, i+1, visitados);

    }

    // Finaliza a execução do programa.
    return 0;
}