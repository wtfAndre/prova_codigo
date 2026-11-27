
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 10

typedef struct {
    int linhas;
    int colunas;
    double valores[MAX][MAX];
} Matriz;

double lerNumero() {
    char entrada[100], extra;
    double valor;

    while (1) {
        if (!fgets(entrada, sizeof(entrada), stdin))
            exit(0);

        if (sscanf(entrada, "%lf %c", &valor, &extra) == 1
            && isfinite(valor))
            return valor;

        printf("Valor invalido. Digite novamente: ");
    }
}

int lerInteiro(int minimo, int maximo) {
    double valor;

    do {
        valor = lerNumero();

        if (valor >= minimo && valor <= maximo
            && valor == (int)valor)
            return (int)valor;

        printf("Digite um inteiro entre %d e %d: ",
               minimo, maximo);
    } while (1);
}

void lerMatriz(Matriz *m) {
    printf("Quantidade de linhas: ");
    m->linhas = lerInteiro(1, MAX);

    printf("Quantidade de colunas: ");
    m->colunas = lerInteiro(1, MAX);

    for (int i = 0; i < m->linhas; i++) {
        for (int j = 0; j < m->colunas; j++) {
            printf("Elemento [%d][%d]: ", i + 1, j + 1);
            m->valores[i][j] = lerNumero();
        }
    }
}

void exibirMatriz(Matriz m) {
    printf("\nMatriz resultante:\n");

    for (int i = 0; i < m.linhas; i++) {
        for (int j = 0; j < m.colunas; j++) {
            printf("%10.2f ", m.valores[i][j]);
        }
        printf("\n");
    }
}

int mesmasDimensoes(Matriz a, Matriz b) {
    return a.linhas == b.linhas &&
           a.colunas == b.colunas;
}

int somar(Matriz *a, Matriz b) {
    if (!mesmasDimensoes(*a, b))
        return 0;

    for (int i = 0; i < a->linhas; i++)
        for (int j = 0; j < a->colunas; j++)
            a->valores[i][j] += b.valores[i][j];

    return 1;
}

int subtrair(Matriz *a, Matriz b) {
    if (!mesmasDimensoes(*a, b))
        return 0;

    for (int i = 0; i < a->linhas; i++)
        for (int j = 0; j < a->colunas; j++)
            a->valores[i][j] -= b.valores[i][j];

    return 1;
}

int multiplicar(Matriz *a, Matriz b) {
    if (a->colunas != b.linhas)
        return 0;

    Matriz resultado = {0};

    resultado.linhas = a->linhas;
    resultado.colunas = b.colunas;

    for (int i = 0; i < a->linhas; i++)
        for (int j = 0; j < b.colunas; j++)
            for (int k = 0; k < a->colunas; k++)
                resultado.valores[i][j] +=
                    a->valores[i][k] * b.valores[k][j];

    *a = resultado;

    return 1;
}

int inverter(Matriz m, Matriz *inversa) {
    if (m.linhas != m.colunas)
        return 0;

    int n = m.linhas;
    double aux[MAX][MAX * 2] = {0};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aux[i][j] = m.valores[i][j];
            aux[i][j + n] = (i == j) ? 1 : 0;
        }
    }

    for (int i = 0; i < n; i++) {
        int pivo = i;

        for (int k = i + 1; k < n; k++) {
            if (fabs(aux[k][i]) > fabs(aux[pivo][i]))
                pivo = k;
        }

        if (fabs(aux[pivo][i]) < 0.000000000001)
            return 0;

        for (int j = 0; j < 2 * n; j++) {
            double temp = aux[i][j];
            aux[i][j] = aux[pivo][j];
            aux[pivo][j] = temp;
        }

        double divisor = aux[i][i];

        for (int j = 0; j < 2 * n; j++)
            aux[i][j] /= divisor;

        for (int k = 0; k < n; k++) {
            if (k != i) {
                double fator = aux[k][i];

                for (int j = 0; j < 2 * n; j++)
                    aux[k][j] -= fator * aux[i][j];
            }
        }
    }

    inversa->linhas = n;
    inversa->colunas = n;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inversa->valores[i][j] = aux[i][j + n];

    return 1;
}

int dividir(Matriz *a, Matriz b) {
    Matriz inversa;

    if (b.linhas != b.colunas) {
        printf("A matriz divisora precisa ser quadrada.\n");
        return 0;
    }

    if (a->colunas != b.linhas)
        return 0;

    if (!inverter(b, &inversa)) {
        printf("Matriz singular ou numericamente instavel.\n");
        return 0;
    }

    return multiplicar(a, inversa);
}

void exibirMenu() {
    printf("\n===== CALCULADORA DE MATRIZES =====\n");
    printf("1 - Adicao\n");
    printf("2 - Subtracao\n");
    printf("3 - Multiplicacao\n");
    printf("4 - Divisao matricial\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

int iniciarSistema(void) {
    Matriz matrizes[MAX];
    Matriz resultado;
    int quantidade, opcao, sucesso;

    printf("Quantidade de matrizes (2 a 10): ");
    quantidade = lerInteiro(2, MAX);

    for (int i = 0; i < quantidade; i++) {
        printf("\nCadastro da matriz %d\n", i + 1);
        lerMatriz(&matrizes[i]);
    }

    do {
        exibirMenu();
        opcao = lerInteiro(0, 4);

        if (opcao == 0)
            break;

        resultado = matrizes[0];
        sucesso = 1;

        for (int i = 1; i < quantidade; i++) {
            switch (opcao) {
                case 1:
                    sucesso = somar(&resultado, matrizes[i]);
                    break;

                case 2:
                    sucesso = subtrair(&resultado, matrizes[i]);
                    break;

                case 3:
                    sucesso = multiplicar(&resultado, matrizes[i]);
                    break;

                case 4:
                    sucesso = dividir(&resultado, matrizes[i]);
                    break;
            }

            if (!sucesso)
                break;
        }

        if (sucesso)
            exibirMatriz(resultado);
        else
            printf("Operacao impossivel. Verifique as matrizes.\n");

    } while (opcao != 0);

    printf("Programa encerrado.\n");

    return 0;
}
