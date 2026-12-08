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

int main(){

    // Declaração de um vetor de inteiros com 10 posições.
    int *X = (int *)malloc(10*sizeof(int));
    if(X == NULL)return 1;

    // Percorre todas as posições do vetor, de 0 até 9.
    for(int i = 0; i < 10; i++){

        // Lê um número inteiro informado pelo usuário
        // e armazena diretamente na posição X[i].
        scanf("%d", (X+i));

        // Verifica se o valor armazenado é menor ou igual a zero.
        if(*(X+i) <= 0){

            // Caso seja, substitui o valor por 1.
            *(X+i) = 1;
        }

        // Exibe o índice da posição e o valor armazenado nela.
        printf("X[%d] = %d\n", i, *(X+i));
    }

    free(X);

    return 0;
}