/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 06/12/2026
Objetivo    : Escrever um programa que reconstrua uma árvore e imprima a pós-ordem.
Dificuldade : Criar a recursão do posOrdem.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

// Define o tamanho máximo dos vetores de caracteres.
#define MAX 30

/*
 * Função: posOrdem
 *
 * Reconstrói logicamente a estrutura da árvore a partir dos percursos
 * em pré-ordem e em ordem, imprimindo seus elementos em pós-ordem.
 *
 * prefixa[] : sequência de caracteres em pré-ordem.
 * posicao[] : vetor auxiliar que indica a posição de cada caractere
 *             na sequência em ordem.
 * indice    : ponteiro para o índice atual da sequência em pré-ordem.
 * inicio    : início do intervalo atual na sequência em ordem.
 * fim       : final do intervalo atual na sequência em ordem.
 */
void posOrdem(char prefixa[], int posicao[], int *indice,
              int inicio, int fim) {

    // Caso-base:
    // Se o início ultrapassar o fim, o intervalo está vazio.
    // Portanto, não há nenhum nó para processar.
    if (inicio > fim) return;

    // Na pré-ordem, o primeiro elemento de uma subárvore é sua raiz.
    // Obtém a raiz correspondente ao intervalo atual.
    char raiz = prefixa[*indice];

    // Avança o índice para acessar o próximo elemento da pré-ordem
    // nas próximas chamadas recursivas.
    (*indice)++;

    // Localiza a posição da raiz na sequência em ordem.
    // Essa posição permite separar a subárvore esquerda da direita.
    int meio = posicao[(unsigned char)raiz];

    // Chamada recursiva para processar a subárvore esquerda.
    // Seus elementos estão antes da raiz na sequência em ordem.
    posOrdem(prefixa, posicao, indice, inicio, meio - 1);

    // Chamada recursiva para processar a subárvore direita.
    // Seus elementos estão depois da raiz na sequência em ordem.
    posOrdem(prefixa, posicao, indice, meio + 1, fim);

    // Imprime a raiz após processar as duas subárvores.
    // Assim, respeita a ordem: esquerda -> direita -> raiz.
    printf("%c", raiz);
}

int main() {

    // Vetores que armazenam os percursos recebidos na entrada.
    char prefixa[MAX];
    char infixa[MAX];

    // Lê pares de sequências até o fim da entrada (EOF).
    // A condição será verdadeira enquanto dois textos forem lidos.
    while (scanf("%s %s", prefixa, infixa) == 2) {

        // Calcula a quantidade de nós da árvore
        // utilizando o tamanho da sequência em pré-ordem.
        int N = strlen(prefixa);

        /*
         * Vetor auxiliar de 256 posições.
         * Cada índice representa um possível valor de caractere.
         * O conteúdo de cada posição indica onde esse caractere
         * aparece na sequência em ordem.
         */
        int posicao[256];

        // Inicializa todas as posições com -1,
        // indicando que ainda não há posições registradas.
        for (int j = 0; j < 256; j++) {
            posicao[j] = -1;
        }

        // Percorre a sequência em ordem e registra
        // a posição de cada caractere no vetor auxiliar.
        for (int j = 0; j < N; j++) {
            posicao[(unsigned char)infixa[j]] = j;
        }

        // Inicializa o índice da pré-ordem.
        // Ele começa em zero, pois a leitura inicia pelo primeiro caractere.
        int indice = 0;

        // Inicia a reconstrução lógica da árvore.
        // O intervalo de 0 até N - 1 representa toda a sequência em ordem.
        // A função imprime diretamente o percurso em pós-ordem.
        posOrdem(prefixa, posicao, &indice, 0, N - 1);

        // Finaliza a saída do caso atual com uma quebra de linha.
        printf("\n");
    }

    return 0;
}