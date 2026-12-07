/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Objetivo    : Encontrar o menor custo de pedágio entre a cidade inicial
              e o destino, respeitando as restrições da rota de serviço.
Dificuldade : Adaptar a representação do grafo às restrições do problema
              e implementar o algoritmo de Dijkstra.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>

// Define a quantidade máxima de cidades.
#define MAX 250

// Representa uma distância infinita, indicando que ainda não existe
// um caminho conhecido entre duas cidades.
#define INF 1000000000

// Matriz de adjacência que representa as conexões entre as cidades.
// grafo[i][j] armazena o custo do deslocamento da cidade i para a cidade j.
int grafo[MAX][MAX];

// Vetor que armazena a menor distância conhecida da cidade inicial
// até cada uma das demais cidades.
int dist[MAX];

// Vetor que indica se uma cidade já foi processada pelo Dijkstra.
// 0 = ainda não visitada.
// 1 = já visitada.
int visitado[MAX];


// Inicializa a matriz de adjacência e as estruturas do Dijkstra.
void inicializar(int N) {

    // Percorre todas as cidades.
    for (int i = 0; i < N; i++) {

        // Inicialmente, todas as cidades possuem distância infinita
        // em relação à cidade de origem.
        dist[i] = INF;

        // Nenhuma cidade foi processada inicialmente.
        visitado[i] = 0;

        // Inicializa todas as conexões da matriz.
        for (int j = 0; j < N; j++) {

            // INF indica que ainda não existe uma estrada
            // cadastrada entre as cidades i e j.
            grafo[i][j] = INF;
        }
    }
}


// Insere uma estrada respeitando as regras da rota de serviço.
// U e V representam as cidades conectadas.
// P representa o custo do pedágio.
// C representa a quantidade de cidades pertencentes à rota obrigatória.
void inserirEstrada(int U, int V, int P, int C) {

    // Se as duas cidades estão fora da rota,
    // a estrada pode ser percorrida nos dois sentidos.
    if (U >= C && V >= C) {
        grafo[U][V] = P;
        grafo[V][U] = P;
    }

    // Se U está fora e V está dentro da rota,
    // só podemos entrar na rota: U -> V.
    else if (U >= C && V < C) {
        grafo[U][V] = P;
    }

    // Se V está fora e U está dentro da rota,
    // só podemos entrar na rota: V -> U.
    else if (V >= C && U < C) {
        grafo[V][U] = P;
    }

    // Se as duas cidades estão na rota,
    // só podemos seguir para a próxima cidade.
    else if (U < C && V < C && U + 1 == V) {
        grafo[U][V] = P;
    }

    // Trata o caso em que a estrada foi informada
    // no sentido inverso, mas ainda conecta cidades consecutivas.
    // A direção permitida continua sendo da menor para a maior.
    else if (U < C && V < C && V + 1 == U) {
        grafo[V][U] = P;
    }
}


// Algoritmo de Dijkstra para encontrar o menor custo
// entre a cidade inicial K e a cidade de destino.
int dijkstra(int N, int K, int destino) {

    // A distância da cidade inicial até ela mesma é zero.
    dist[K] = 0;

    // Executa o processamento das cidades.
    // Em cada iteração, uma cidade é escolhida e processada.
    for (int i = 0; i < N; i++) {

        // Armazena a menor distância encontrada na busca atual.
        int menor = INF;

        // Armazena o índice da cidade escolhida.
        // -1 indica que nenhuma cidade foi encontrada ainda.
        int atual = -1;

        // Procura a cidade não visitada que possui
        // a menor distância conhecida a partir da origem.
        for (int j = 0; j < N; j++) {

            if (!visitado[j] && dist[j] < menor) {
                menor = dist[j];
                atual = j;
            }
        }

        // Se nenhuma cidade alcançável foi encontrada,
        // não existem outros caminhos para processar.
        if (atual == -1) break;

        // Marca a cidade escolhida como visitada.
        // Sua menor distância já foi determinada.
        visitado[atual] = 1;

        // Percorre todas as possíveis cidades vizinhas
        // para verificar se existe um caminho mais barato.
        for (int j = 0; j < N; j++) {

            // Verifica se existe uma estrada de atual para j.
            // Também verifica se passar pela cidade atual
            // permite encontrar uma distância menor até j.
            if (grafo[atual][j] != INF &&
                dist[j] > dist[atual] + grafo[atual][j]) {

                // Atualiza a menor distância conhecida
                // até a cidade j.
                dist[j] = dist[atual] + grafo[atual][j];
            }
        }
    }

    // Retorna a menor distância encontrada até o destino.
    return dist[destino];
}


int main() {

    // N = quantidade de cidades.
    // M = quantidade de estradas.
    // C = quantidade de cidades da rota de serviço.
    // K = cidade onde o veículo está localizado.
    int N, M, C, K;

    // Lê os casos de teste até encontrar quatro zeros.
    // A leitura continua enquanto quatro valores forem recebidos.
    while (scanf("%d %d %d %d", &N, &M, &C, &K) == 4) {

        // Condição de encerramento da entrada.
        if (N == 0 && M == 0 && C == 0 && K == 0) {
            break;
        }

        // Inicializa a matriz de adjacência,
        // o vetor de distâncias e o vetor de visitados.
        inicializar(N);

        // Lê todas as estradas do grafo.
        for (int i = 0; i < M; i++) {

            // U e V representam as cidades conectadas.
            // P representa o custo do pedágio da estrada.
            int U, V, P;

            // Lê os dados da estrada.
            scanf("%d %d %d", &U, &V, &P);

            // Insere a estrada na matriz de adjacência,
            // respeitando as restrições da rota obrigatória.
            inserirEstrada(U, V, P, C);
        }

        // O destino é sempre a última cidade da rota obrigatória,
        // identificada pelo índice C - 1.
        //
        // Executa Dijkstra a partir da cidade K
        // e imprime o menor custo para chegar ao destino.
        printf("%d\n", dijkstra(N, K, C - 1));
    }

    return 0;
}