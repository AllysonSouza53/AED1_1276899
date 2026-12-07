/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 06/12/2026
Objetivo    : criar um vetor com ponteiros e usa-lo.
Dificuldade : Nada.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    // Aloca dinamicamente um espaço na memória para armazenar
    // 10 números inteiros. A variável vetor recebe o endereço
    // do primeiro elemento desse espaço.
    int *vetor = malloc(10 * sizeof(int));

    // Percorre as 10 posições do vetor para realizar a leitura
    // e verificar se os valores precisam ser substituídos.
    for (int i = 0; i < 10; i++) {

        // Lê um número inteiro e o armazena no endereço
        // correspondente à posição i.
        // vetor + i representa o endereço da posição i.
        scanf("%d", vetor + i);

        // Acessa o conteúdo armazenado no endereço da posição i
        // e verifica se o valor é menor ou igual a zero.
        if (*(vetor + i) <= 0) {

            // Se a condição for verdadeira, substitui o valor
            // armazenado nessa posição por 1.
            *(vetor + i) = 1;
        }
    }

    // Percorre novamente as 10 posições do vetor,
    // desta vez para imprimir os valores armazenados.
    for (int i = 0; i < 10; i++) {

        // Imprime o índice da posição e o valor armazenado nela.
        // *(vetor + i) acessa o conteúdo do endereço da posição i.
        printf("X[%d] = %d\n", i, *(vetor + i));
    }

    // Libera o espaço de memória que foi reservado anteriormente
    // com malloc, evitando deixar memória alocada sem necessidade.
    free(vetor);

    return 0;
}
