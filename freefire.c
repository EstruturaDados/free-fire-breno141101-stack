/*
  Torre de Resgate - Sistema de Prioritização de Componentes
  - Cadastro de até 20 componentes (nome, tipo, prioridade)
  - Ordenações:
      * bubbleSortNome (por nome - string)    -> counts comparisons
      * insertionSortTipo (por tipo - string) -> counts comparisons
      * selectionSortPrioridade (por prioridade - int) -> counts comparisons
  - Busca binária por nome (após ordenar por nome) retornando comparações
  - medirTempo wrapper para medir tempo de execução (clock()) e capturar comparações
  - Interface em menu, uso de fgets para entrada segura
  - Comentado e modularizado
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define MAX_NOME 30
#define MAX_TIPO 20

/* Estrutura do componente */
typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int prioridade; /* 1..10 */
} Componente;

/* Protótipos exigidos e utilitários */
void selectionSortPrioridade(Componente arr[], int n, long *comparacoes);
void insertionSortTipo(Componente arr[], int n, long *comparacoes);
void bubbleSortNome(Componente arr[], int n, long *comparacoes); /* bubble para nome (string) */
int buscaBinariaPorNome(Componente arr[], int n, const char chave[], long *comparacoes);
void mostrarComponentes(Componente arr[], int n);
void medirTempo(void (*algoritmo)(Componente*, int, long*), Componente arr[], int n, long *comparacoes, double *tempoSeg);

/* Funções auxiliares de entrada/trim */
void lerString(char *buffer, int tamanho);
void limparBufferStdin();

/* --- Implementações --- */

/* medirTempo: recebe um ponteiro para função de ordenação com assinatura (Componente*,int,long*)
   Executa a função e mede o tempo via clock(), devolve comparações e tempo em segundos. */
void medirTempo(void (*algoritmo)(Componente*, int, long*), Componente arr[], int n, long *comparacoes, double *tempoSeg) {
    clock_t inicio = clock();
    *comparacoes = 0;
    algoritmo(arr, n, comparacoes); /* algoritmo atualiza comparacoes via ponteiro */
    clock_t fim = clock();
    *tempoSeg = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
}

/* Bubble sort por nome (ordenação lexicográfica) */
void bubbleSortNome(Componente arr[], int n, long *comparacoes) {
    int trocou;
    for (int i = 0; i < n - 1; ++i) {
        trocou = 0;
        for (int j = 0; j < n - 1 - i; ++j) {
            /* uma comparação entre strings conta como 1 */
            (*comparacoes)++;
            if (strcmp(arr[j].nome, arr[j+1].nome) > 0) {
                Componente tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
                trocou = 1;
            }
        }
        if (!trocou) break;
    }
}

/* Insertion sort por tipo (string) */
void insertionSortTipo(Componente arr[], int n, long *comparacoes) {
    for (int i = 1; i < n; ++i) {
        Componente chave = arr[i];
        int j = i - 1;
        /* cada strcmp contado como 1 comparação */
        while (j >= 0) {
            (*comparacoes)++;
            if (strcmp(arr[j].tipo, chave.tipo) > 0) {
                arr[j+1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j+1] = chave;
    }
}

/* Selection sort por prioridade (int) - ordena em ordem crescente de prioridade (1 = maior urgência) */
void selectionSortPrioridade(Componente arr[], int n, long *comparacoes) {
    for (int i = 0; i < n - 1; ++i) {
        int idxMin = i;
        for (int j = i + 1; j < n; ++j) {
            (*comparacoes)++;
            if (arr[j].prioridade < arr[idxMin].prioridade) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            Componente tmp = arr[i];
            arr[i] = arr[idxMin];
            arr[idxMin] = tmp;
        }
    }
}

/* Busca binária por nome (aplicável somente se array estiver ordenado por nome)
   Retorna índice encontrado ou -1; contabiliza número de comparações (cada strcmp é 1). */
int buscaBinariaPorNome(Componente arr[], int n, const char chave[], long *comparacoes) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*comparacoes)++;
        int cmp = strcmp(arr[mid].nome, chave);
        if (cmp == 0) return mid;
        else if (cmp < 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

/* Mostrar vetor de componentes formatado */
void mostrarComponentes(Componente arr[], int n) {
    printf("\n--- Componentes (%d) ---\n", n);
    printf("%-3s | %-28s | %-18s | %-9s\n", " #", "NOME", "TIPO", "PRIORIDADE");
    printf("----+------------------------------+--------------------+----------\n");
    for (int i = 0; i < n; ++i) {
        printf("%3d | %-28s | %-18s | %9d\n", i, arr[i].nome, arr[i].tipo, arr[i].prioridade);
    }
    printf("------------------------------\n");
}

/* Ler string com fgets e retirar newline */
void lerString(char *buffer, int tamanho) {
    if (fgets(buffer, tamanho, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
}

/* Limpa resto do stdin quando necessário */
void limparBufferStdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* --- Função principal com menu interativo --- */
int main() {
    Componente lista[MAX_COMPONENTES];
    int n = 0;

    printf("=== SISTEMA DE MONTAGEM DA TORRE DE FUGA ===\n\n");
    printf("Cadastro de componentes (max %d). Deixe o nome vazio para terminar.\n", MAX_COMPONENTES);

    /* Entrada de componentes */
    for (int i = 0; i < MAX_COMPONENTES; ++i) {
        char nome[MAX_NOME];
        char tipo[MAX_TIPO];
        char linha[64];
        int prioridade = 0;

        printf("\nComponente %d - Nome: ", i);
        lerString(nome, MAX_NOME);
        if (strlen(nome) == 0) break; /* fim de cadastro por nome vazio */

        printf("Componente %d - Tipo (ex: controle, suporte, propulsao): ", i);
        lerString(tipo, MAX_TIPO);

        while (1) {
            printf("Componente %d - Prioridade (1 a 10): ", i);
            if (fgets(linha, sizeof(linha), stdin) == NULL) {
                prioridade = 1; break;
            }
            if (sscanf(linha, "%d", &prioridade) == 1 && prioridade >= 1 && prioridade <= 10) break;
            printf("Entrada invalida. Digite um inteiro entre 1 e 10.\n");
        }

        strncpy(lista[n].nome, nome, MAX_NOME - 1); lista[n].nome[MAX_NOME - 1] = '\0';
        strncpy(lista[n].tipo, tipo, MAX_TIPO - 1); lista[n].tipo[MAX_TIPO - 1] = '\0';
        lista[n].prioridade = prioridade;
        n++;
        if (n >= MAX_COMPONENTES) break;
    }

    if (n == 0) {
        printf("Nenhum componente cadastrado. Encerrando.\n");
        return 0;
    }

    /* Menu principal */
    int opcao = 0;
    Componente copia[MAX_COMPONENTES]; /* para manter cópia original enquanto testa ordenações */
    while (1) {
        printf("\n--- MENU ---\n");
        printf("1) Mostrar componentes cadastrados\n");
        printf("2) Ordenar por NOME (bubble sort) e exibir (recomendado para busca binaria)\n");
        printf("3) Ordenar por TIPO (insertion sort) e exibir\n");
        printf("4) Ordenar por PRIORIDADE (selection sort) e exibir\n");
        printf("5) Busca binaria por NOME (requer ordenacao por NOME primeiro)\n");
        printf("6) Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Tente novamente.\n");
            limparBufferStdin();
            continue;
        }
        limparBufferStdin(); /* limpa resto da linha */

        if (opcao == 1) {
            mostrarComponentes(lista, n);
        } else if (opcao >= 2 && opcao <= 4) {
            /* copiar original para cópia para ordenar */
            for (int i = 0; i < n; ++i) copia[i] = lista[i];

            long comparacoes = 0;
            double tempo = 0.0;

            if (opcao == 2) {
                medirTempo(bubbleSortNome, copia, n, &comparacoes, &tempo);
                printf("\nResultado: Ordenado por NOME (bubble sort)\n");
            } else if (opcao == 3) {
                medirTempo(insertionSortTipo, copia, n, &comparacoes, &tempo);
                printf("\nResultado: Ordenado por TIPO (insertion sort)\n");
            } else { /* opcao == 4 */
                medirTempo(selectionSortPrioridade, copia, n, &comparacoes, &tempo);
                printf("\nResultado: Ordenado por PRIORIDADE (selection sort)\n");
            }

            mostrarComponentes(copia, n);
            printf("Comparacoes realizadas: %ld\n", comparacoes);
            printf("Tempo de execucao: %.6f segundos\n", tempo);

            /* pergunta se jogador deseja sobrescrever a lista original com a ordenacao atual */
            char resp[8];
            printf("Deseja aplicar esta ordenacao como a ordem atual da montagem? (s/n): ");
            lerString(resp, sizeof(resp));
            if (resp[0] == 's' || resp[0] == 'S') {
                for (int i = 0; i < n; ++i) lista[i] = copia[i];
                printf("Ordem atual atualizada.\n");
            } else {
                printf("Ordem atual NAO alterada.\n");
            }
        } else if (opcao == 5) {
            /* busca binaria por nome: solicita nome e executa */
            char chave[MAX_NOME];
            printf("Atenção: busca binária funciona corretamente apenas se a lista atual estiver ordenada por NOME.\n");
            printf("Digite o nome do componente chave a procurar: ");
            lerString(chave, MAX_NOME);
            long comparacoesBusca = 0;
            int idx = buscaBinariaPorNome(lista, n, chave, &comparacoesBusca);
            if (idx >= 0) {
                printf("Componente encontrado no indice %d:\n", idx);
                printf("Nome: %s | Tipo: %s | Prioridade: %d\n", lista[idx].nome, lista[idx].tipo, lista[idx].prioridade);
                printf("Comparacoes na busca: %ld\n", comparacoesBusca);
            } else {
                printf("Componente NAO encontrado. Comparacoes na busca: %ld\n", comparacoesBusca);
            }
        } else if (opcao == 6) {
            printf("Encerrando. Boa sorte na montagem da torre!\n");
            break;
        } else {
            printf("Opcao invalida. Tente novamente.\n");
        }
    }

    return 0;
}
