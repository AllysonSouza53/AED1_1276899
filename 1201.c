/* --------------------------------------------------------------------------
Disciplina  : Algoritmos e Estruturas de Dados 2026S1
Nome        : Allyson Kayk de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Objetivo    : Implementar operações de inserção, pesquisa, remoção e
              percursos em uma Árvore Binária de Pesquisa (ABP).
Dificuldade : Implementar a remoção de nós considerando seus diferentes
              casos e compreender a manipulação dos ponteiros.
Uso de IA   : Interpretação do problema, aprendizado de conceitos, consulta
              de linguagem e documentação.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa um nó da Árvore Binária de Pesquisa.
typedef struct No {

    // Valor inteiro armazenado no nó.
    int valor;

    // Ponteiro para o filho esquerdo.
    // Armazena valores menores que o valor do nó atual.
    struct No *esq;

    // Ponteiro para o filho direito.
    // Armazena valores maiores que o valor do nó atual.
    struct No *dir;

} No;


// Cria um novo nó e inicializa seus ponteiros.
No *criarNo(int valor) {

    // Aloca dinamicamente memória suficiente para armazenar um nó.
    No *novo = malloc(sizeof(No));

    // Verifica se a alocação de memória foi realizada corretamente.
    if (novo == NULL) {
        return NULL;
    }

    // Armazena o valor recebido no novo nó.
    novo->valor = valor;

    // Inicializa os ponteiros dos filhos como NULL,
    // indicando que o nó ainda não possui filhos.
    novo->esq = NULL;
    novo->dir = NULL;

    // Retorna o endereço do novo nó criado.
    return novo;
}


// Insere um valor na Árvore Binária de Pesquisa.
No *inserir(No *raiz, int valor) {

    // Caso-base da recursão:
    // Se a posição estiver vazia, cria um novo nó.
    // Esse nó ocupará a posição disponível na árvore.
    if (raiz == NULL) {
        return criarNo(valor);
    }

    // Se o valor for menor que o valor da raiz atual,
    // a inserção deverá acontecer na subárvore esquerda.
    if (valor < raiz->valor) {

        // A chamada recursiva procura a posição adequada
        // na subárvore esquerda.
        // O retorno atualiza o ponteiro do filho esquerdo.
        raiz->esq = inserir(raiz->esq, valor);
    }

    // Se o valor for maior que o valor da raiz atual,
    // a inserção deverá acontecer na subárvore direita.
    else if (valor > raiz->valor) {

        // A chamada recursiva procura a posição adequada
        // na subárvore direita.
        // O retorno atualiza o ponteiro do filho direito.
        raiz->dir = inserir(raiz->dir, valor);
    }

    // Se o valor já existir, nenhuma inserção é realizada.
    // Retorna a raiz atual para preservar a estrutura da árvore.
    return raiz;
}


// Pesquisa um valor na árvore.
int pesquisar(No *raiz, int valor) {

    // Caso-base:
    // Se a árvore estiver vazia, o valor não foi encontrado.
    if (raiz == NULL) {
        return 0;
    }

    // Verifica se o valor armazenado no nó atual
    // corresponde ao valor procurado.
    if (raiz->valor == valor) {
        return 1;
    }

    // Se o valor procurado for menor que o valor atual,
    // a pesquisa continua exclusivamente na subárvore esquerda.
    if (valor < raiz->valor) {
        return pesquisar(raiz->esq, valor);
    }

    // Caso contrário, o valor procurado é maior.
    // A pesquisa continua na subárvore direita.
    return pesquisar(raiz->dir, valor);
}


// Encontra o maior nó presente em uma subárvore.
No *maiorDireita(No *raiz) {

    // Na Árvore Binária de Pesquisa, os maiores valores
    // estão sempre localizados no caminho mais à direita.
    //
    // Enquanto existir um filho direito, continua avançando.
    while (raiz != NULL && raiz->dir != NULL) {
        raiz = raiz->dir;
    }

    // Quando não houver mais filho direito,
    // o nó atual será o maior da subárvore.
    return raiz;
}


// Remove um valor da Árvore Binária de Pesquisa.
No *remover(No *raiz, int valor) {

    // Caso-base:
    // Se a árvore estiver vazia, não existe elemento para remover.
    if (raiz == NULL) {
        return NULL;
    }

    // Se o valor procurado for menor que o valor atual,
    // continua a busca na subárvore esquerda.
    if (valor < raiz->valor) {

        // A chamada recursiva procura o elemento na esquerda.
        // O retorno atualiza o ponteiro do filho esquerdo,
        // caso algum nó tenha sido removido nessa subárvore.
        raiz->esq = remover(raiz->esq, valor);
    }

    // Se o valor procurado for maior que o valor atual,
    // continua a busca na subárvore direita.
    else if (valor > raiz->valor) {

        // A chamada recursiva procura o elemento na direita.
        // O retorno atualiza o ponteiro do filho direito.
        raiz->dir = remover(raiz->dir, valor);
    }

    // Quando o valor procurado é igual ao valor do nó atual,
    // significa que encontramos o elemento que deverá ser removido.
    else {

        // CASO 1:
        // O nó não possui filhos.
        // Portanto, pode ser removido diretamente.
        if (raiz->esq == NULL && raiz->dir == NULL) {

            // Libera a memória ocupada pelo nó.
            free(raiz);

            // Retorna NULL para indicar que a posição
            // anteriormente ocupada pelo nó ficou vazia.
            return NULL;
        }

        // CASO 2:
        // O nó não possui filho esquerdo,
        // mas possui filho direito.
        else if (raiz->esq == NULL) {

            // Guarda o endereço do filho direito.
            // Esse filho assumirá a posição do nó removido.
            No *temp = raiz->dir;

            // Libera a memória do nó que será removido.
            free(raiz);

            // Retorna o endereço do filho direito
            // para atualizar o ponteiro do nó anterior.
            return temp;
        }

        // CASO 3:
        // O nó não possui filho direito,
        // mas possui filho esquerdo.
        else if (raiz->dir == NULL) {

            // Guarda o endereço do filho esquerdo.
            // Esse filho assumirá a posição do nó removido.
            No *temp = raiz->esq;

            // Libera a memória do nó que será removido.
            free(raiz);

            // Retorna o endereço do filho esquerdo
            // para atualizar o ponteiro do nó anterior.
            return temp;
        }

        // CASO 4:
        // O nó possui dois filhos.
        // Nesse caso, não podemos simplesmente liberar o nó,
        // pois precisamos preservar a propriedade da ABP.
        else {

            // Encontra o maior elemento da subárvore esquerda.
            // Esse elemento é chamado de antecessor em ordem.
            No *temp = maiorDireita(raiz->esq);

            // Copia o valor do antecessor para o nó atual.
            // Assim, substituímos o valor que desejamos remover
            // por um valor que mantém a propriedade da ABP.
            raiz->valor = temp->valor;

            // Remove o nó que forneceu o valor substituto
            // da sua posição original na subárvore esquerda.
            raiz->esq = remover(raiz->esq, temp->valor);
        }
    }

    // Retorna a raiz atualizada da subárvore.
    // Isso permite que as chamadas anteriores mantenham
    // os ponteiros da árvore corretamente conectados.
    return raiz;
}


// Imprime os elementos em pré-ordem: raiz, esquerda, direita.
void prefixa(No *raiz, int *primeiro) {

    // Caso-base:
    // Se o nó atual for NULL, não existe elemento para imprimir.
    if (raiz == NULL) {
        return;
    }

    // Controla a impressão dos espaços entre os valores.
    // A variável primeiro indica se algum elemento já foi impresso.
    if (*primeiro) {

        // Imprime o primeiro valor sem espaço antes dele.
        printf("%d", raiz->valor);

        // Indica que o primeiro elemento já foi impresso.
        *primeiro = 0;

    } else {

        // Os próximos valores são impressos com um espaço anterior.
        printf(" %d", raiz->valor);
    }

    // Percorre recursivamente a subárvore esquerda.
    prefixa(raiz->esq, primeiro);

    // Percorre recursivamente a subárvore direita.
    prefixa(raiz->dir, primeiro);
}


// Imprime os elementos em ordem: esquerda, raiz, direita.
void infixa(No *raiz, int *primeiro) {

    // Caso-base:
    // Se o nó atual for NULL, encerra essa chamada recursiva.
    if (raiz == NULL) {
        return;
    }

    // Primeiro, percorre toda a subárvore esquerda.
    infixa(raiz->esq, primeiro);

    // Depois, imprime o valor do nó atual.
    if (*primeiro) {

        // Imprime o primeiro valor sem espaço anterior.
        printf("%d", raiz->valor);

        // Atualiza o controle de impressão.
        *primeiro = 0;

    } else {

        // Imprime os demais valores separados por espaços.
        printf(" %d", raiz->valor);
    }

    // Por último, percorre a subárvore direita.
    infixa(raiz->dir, primeiro);
}


// Imprime os elementos em pós-ordem: esquerda, direita, raiz.
void posfixa(No *raiz, int *primeiro) {

    // Caso-base:
    // Se o nó atual for NULL, não há elemento para processar.
    if (raiz == NULL) {
        return;
    }

    // Primeiro, percorre toda a subárvore esquerda.
    posfixa(raiz->esq, primeiro);

    // Depois, percorre toda a subárvore direita.
    posfixa(raiz->dir, primeiro);

    // Somente depois de percorrer os dois filhos,
    // imprime o valor do nó atual.
    if (*primeiro) {

        // Imprime o primeiro valor sem espaço anterior.
        printf("%d", raiz->valor);

        // Atualiza o controle de impressão.
        *primeiro = 0;

    } else {

        // Imprime os demais valores separados por espaços.
        printf(" %d", raiz->valor);
    }
}


// Libera toda a memória ocupada pela árvore.
void liberarArvore(No *raiz) {

    // Caso-base:
    // Se o nó atual for NULL, não existe memória para liberar.
    if (raiz == NULL) {
        return;
    }

    // Libera recursivamente a subárvore esquerda.
    liberarArvore(raiz->esq);

    // Libera recursivamente a subárvore direita.
    liberarArvore(raiz->dir);

    // Depois de liberar os filhos, libera o próprio nó.
    // Essa ordem evita perder o acesso aos endereços dos filhos.
    free(raiz);
}


int main() {

    // Inicializa a árvore vazia.
    // A raiz será NULL até que o primeiro elemento seja inserido.
    No *raiz = NULL;

    // Vetor que armazena o comando recebido.
    // Exemplos: I, R, P, PREFIXA, INFIXA e POSFIXA.
    char comando[10];

    // Variável que armazena o valor utilizado nas operações
    // de inserção, remoção e pesquisa.
    int valor;

    // Lê os comandos até o fim da entrada (EOF).
    // A leitura continua enquanto um comando for recebido.
    while (scanf("%9s", comando) == 1) {

        // OPERAÇÃO DE INSERÇÃO:
        // Insere um novo valor na Árvore Binária de Pesquisa.
        if (strcmp(comando, "I") == 0) {

            // Lê o valor que será inserido.
            scanf("%d", &valor);

            // Executa a inserção e atualiza a raiz da árvore.
            raiz = inserir(raiz, valor);
        }

        // OPERAÇÃO DE REMOÇÃO:
        // Remove um valor existente na árvore.
        else if (strcmp(comando, "R") == 0) {

            // Lê o valor que deverá ser removido.
            scanf("%d", &valor);

            // Executa a remoção e atualiza a raiz da árvore.
            // Essa atualização é importante caso o próprio nó raiz
            // seja removido e substituído por outro nó.
            raiz = remover(raiz, valor);
        }

        // OPERAÇÃO DE PESQUISA:
        // Verifica se determinado valor está presente na árvore.
        else if (strcmp(comando, "P") == 0) {

            // Lê o valor que será procurado.
            scanf("%d", &valor);

            // Executa a pesquisa e verifica o resultado.
            if (pesquisar(raiz, valor)) {

                // Caso o valor seja encontrado, informa sua existência.
                printf("%d existe\n", valor);

            } else {

                // Caso contrário, informa que o valor não existe.
                printf("%d nao existe\n", valor);
            }
        }

        // PERCURSO EM PRÉ-ORDEM:
        // Visita primeiro a raiz, depois a esquerda e por último a direita.
        else if (strcmp(comando, "PREFIXA") == 0) {

            // Controla a impressão do primeiro elemento,
            // evitando que seja impresso um espaço antes dele.
            int primeiro = 1;

            // Executa o percurso em pré-ordem.
            prefixa(raiz, &primeiro);

            // Finaliza a impressão do percurso com uma quebra de linha.
            printf("\n");
        }

        // PERCURSO EM ORDEM:
        // Visita primeiro a esquerda, depois a raiz e por último a direita.
        else if (strcmp(comando, "INFIXA") == 0) {

            // Inicializa o controle de impressão.
            int primeiro = 1;

            // Executa o percurso em ordem.
            // Em uma ABP, esse percurso imprime os valores em ordem crescente.
            infixa(raiz, &primeiro);

            // Finaliza a impressão do percurso com uma quebra de linha.
            printf("\n");
        }

        // PERCURSO EM PÓS-ORDEM:
        // Visita primeiro a esquerda, depois a direita e por último a raiz.
        else if (strcmp(comando, "POSFIXA") == 0) {

            // Inicializa o controle de impressão.
            int primeiro = 1;

            // Executa o percurso em pós-ordem.
            posfixa(raiz, &primeiro);

            // Finaliza a impressão do percurso com uma quebra de linha.
            printf("\n");
        }
    }

    // Libera todos os nós restantes antes de encerrar o programa.
    // A liberação é feita recursivamente, começando pelos filhos.
    liberarArvore(raiz);

    return 0;
}