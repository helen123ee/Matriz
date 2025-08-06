#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Função de soma
int soma(int a, int b) {
    return a + b;
}

// Função de multiplicação
int multiplicacao(int a, int b) {
    return a * b;
}

// Função para imprimir a matriz
void imprimirMatriz(int mat[MAX][MAX], int n, char nome) {
    printf("\nMatriz %c:\n", nome);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Lê uma matriz do arquivo e verifica se é quadrada
int lerMatriz(FILE *f, int matriz[MAX][MAX]) {
    char linha[1024];
    int linhaAtual = 0;
    int colunas = -1;

    while (fgets(linha, sizeof(linha), f)) {
        // Ignora linha vazia
        if (linha[0] == '\n' || linha[0] == '\r')
            break;

        int valor, colunaAtual = 0;
        char *token = strtok(linha, " \t\r\n");
        while (token != NULL) {
            sscanf(token, "%d", &valor);
            matriz[linhaAtual][colunaAtual++] = valor;
            token = strtok(NULL, " \t\r\n");
        }

        if (colunas == -1)
            colunas = colunaAtual;
        else if (colunas != colunaAtual) {
            printf("Erro: linhas com número diferente de colunas.\n");
            exit(1);
        }

        linhaAtual++;
    }

    if (linhaAtual != colunas) {
        printf("Erro: matriz não é quadrada (%d linhas x %d colunas).\n", linhaAtual, colunas);
        exit(1);
    }

    return linhaAtual;
}

int main() {
    FILE *arquivo = fopen("matriz.txt", "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    printf("Lendo matriz A...\n");
    int n = lerMatriz(arquivo, A);

    printf("Lendo matriz B...\n");
    int n2 = lerMatriz(arquivo, B);

    fclose(arquivo);

    if (n != n2) {
        printf("Erro: as matrizes devem ter o mesmo tamanho.\n");
        return 1;
    }

    imprimirMatriz(A, n, 'A');
    imprimirMatriz(B, n, 'B');

    printf("\n--- Passo a passo da multiplicação ---\n");

    // Multiplicação de matrizes usando as funções soma() e multiplicacao()
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int total = 0;
            for (int k = 0; k < n; k++) {
                int prod = multiplicacao(A[i][k], B[k][j]);
                printf("A[%d][%d] * B[%d][%d] = %d * %d = %d\n",
                       i, k, k, j, A[i][k], B[k][j], prod);
                total = soma(total, prod);
            }
            C[i][j] = total;
            printf("C[%d][%d] = %d\n\n", i, j, C[i][j]);
        }
    }

    imprimirMatriz(C, n, 'C');

    return 0;
}

