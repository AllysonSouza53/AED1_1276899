/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 06/12/2026
Objetivo    : criar e preecher matrizes quadradas com potencias de 2.
Dificuldade : entender o uso do long long e os varios loops.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    // Variável que armazenará a dimensão da matriz quadrada.
    int N;

    // Lê as dimensões das matrizes até encontrar N = 0
    // ou até que não seja possível realizar outra leitura.
    while (scanf("%d", &N) == 1 && N != 0) {

        // Aloca dinamicamente um bloco contínuo de memória
        // suficiente para armazenar N * N elementos do tipo long long.
        // A matriz será armazenada linearmente na memória.
        long long *matriz = malloc(N * N * sizeof(long long));

        // Define o primeiro elemento da matriz como 1.
        // Esse valor será utilizado para determinar o início de cada linha.
        long long inicio = 1;

        // Percorre as linhas da matriz.
        for (int i = 0; i < N; i++) {

            // O primeiro elemento da linha atual será igual
            // ao valor de inicio.
            long long valor = inicio;

            // Percorre as colunas da linha atual.
            for (int j = 0; j < N; j++) {

                // Calcula a posição do elemento na memória:
                // i * N representa o deslocamento até o início da linha;
                // j representa o deslocamento até a coluna desejada.
                // O operador * acessa o conteúdo desse endereço.
                *(matriz + i * N + j) = valor;

                // Dobra o valor para obter o próximo elemento da linha,
                // pois cada elemento é uma potência de 2.
                valor *= 2;
            }

            // Dobra o valor inicial para que a próxima linha
            // comece com o dobro do início da linha anterior.
            inicio *= 2;
        }

        // Obtém o último elemento da matriz, que também é
        // o maior elemento, pois os valores crescem da esquerda
        // para a direita e de cima para baixo.
        long long maior = *(matriz + N * N - 1);

        // Variável que armazenará a quantidade de dígitos
        // do maior elemento da matriz.
        int largura = 0;

        // Conta quantos dígitos existem no maior elemento.
        // A cada divisão inteira por 10, um dígito é removido.
        while (maior > 0) {
            largura++;
            maior /= 10;
        }

        // Percorre novamente todas as linhas da matriz
        // para realizar a impressão dos elementos.
        for (int i = 0; i < N; i++) {

            // Percorre todas as colunas da linha atual.
            for (int j = 0; j < N; j++) {

                // Verifica se o elemento não é o primeiro da linha.
                // Se não for, imprime um espaço antes do próximo número.
                if (j > 0) {
                    printf(" ");
                }

                // Imprime o elemento da posição (i, j).
                // %*lld permite definir a largura do campo
                // utilizando o valor armazenado na variável largura.
                // Isso mantém os números alinhados na impressão.
                printf("%*lld", largura, *(matriz + i * N + j));
            }

            // Após imprimir todos os elementos de uma linha,
            // realiza uma quebra de linha.
            printf("\n");
        }

        // Imprime uma linha em branco para separar
        // a matriz atual da próxima matriz.
        printf("\n");

        // Libera o espaço de memória reservado anteriormente
        // com malloc, evitando desperdício de memória.
        free(matriz);
    }

    return 0;
}