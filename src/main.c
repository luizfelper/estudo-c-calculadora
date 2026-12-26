/*
 * calculadora — calculadora simples de linha de comando, para estudos em C.
 *
 * Uso:
 *   calculadora <numero1> <operador> <numero2>
 *   calculadora --help
 *   calculadora --version
 *
 * Operadores suportados: +  -  *  /  %  ^
 *   %  resto da divisão (inteiros)
 *   ^  potência
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define VERSAO "1.0.0"

/* Mostra a ajuda de uso no fluxo indicado (stdout ou stderr). */
static void mostrar_ajuda(FILE *fluxo)
{
    fprintf(fluxo,
        "calculadora %s — calculadora simples de linha de comando\n"
        "\n"
        "Uso:\n"
        "  calculadora <numero1> <operador> <numero2>\n"
        "  calculadora --help\n"
        "  calculadora --version\n"
        "\n"
        "Operadores: +  -  *  /  %% (resto)  ^ (potencia)\n"
        "\n"
        "Exemplos:\n"
        "  calculadora 2 + 3        -> 5\n"
        "  calculadora 10 / 4       -> 2.5\n"
        "  calculadora 2 ^ 10       -> 1024\n",
        VERSAO);
}

/*
 * Converte uma string em double.
 * Retorna 1 se a conversão consumiu a string inteira, 0 caso contrário.
 */
static int converter_numero(const char *texto, double *saida)
{
    char *fim = NULL;
    double valor = strtod(texto, &fim);

    /* Nada convertido ou sobrou lixo no final: número inválido. */
    if (fim == texto || *fim != '\0') {
        return 0;
    }
    *saida = valor;
    return 1;
}

/* Imprime o resultado sem casas decimais desnecessárias. */
static void imprimir_resultado(double resultado)
{
    if (resultado == (long long)resultado) {
        printf("%lld\n", (long long)resultado);
    } else {
        printf("%g\n", resultado);
    }
}

int main(int argc, char *argv[])
{
    if (argc == 2 && (strcmp(argv[1], "--help") == 0 ||
                      strcmp(argv[1], "-h") == 0)) {
        mostrar_ajuda(stdout);
        return EXIT_SUCCESS;
    }

    if (argc == 2 && (strcmp(argv[1], "--version") == 0 ||
                      strcmp(argv[1], "-v") == 0)) {
        printf("calculadora %s\n", VERSAO);
        return EXIT_SUCCESS;
    }

    if (argc != 4) {
        fprintf(stderr, "Erro: número de argumentos inválido.\n\n");
        mostrar_ajuda(stderr);
        return EXIT_FAILURE;
    }

    double a, b, resultado;

    if (!converter_numero(argv[1], &a)) {
        fprintf(stderr, "Erro: '%s' não é um número válido.\n", argv[1]);
        return EXIT_FAILURE;
    }
    if (!converter_numero(argv[3], &b)) {
        fprintf(stderr, "Erro: '%s' não é um número válido.\n", argv[3]);
        return EXIT_FAILURE;
    }

    /* O operador precisa ter exatamente um caractere. */
    if (strlen(argv[2]) != 1) {
        fprintf(stderr, "Erro: operador inválido: '%s'.\n", argv[2]);
        return EXIT_FAILURE;
    }

    switch (argv[2][0]) {
    case '+':
        resultado = a + b;
        break;
    case '-':
        resultado = a - b;
        break;
    case '*':
        resultado = a * b;
        break;
    case '/':
        if (b == 0) {
            fprintf(stderr, "Erro: divisão por zero.\n");
            return EXIT_FAILURE;
        }
        resultado = a / b;
        break;
    case '%':
        if ((long long)b == 0) {
            fprintf(stderr, "Erro: divisão por zero.\n");
            return EXIT_FAILURE;
        }
        resultado = (double)((long long)a % (long long)b);
        break;
    case '^':
        resultado = pow(a, b);
        break;
    default:
        fprintf(stderr, "Erro: operador inválido: '%s'.\n", argv[2]);
        fprintf(stderr, "Operadores válidos: + - * / %% ^\n");
        return EXIT_FAILURE;
    }

    imprimir_resultado(resultado);
    return EXIT_SUCCESS;
}
