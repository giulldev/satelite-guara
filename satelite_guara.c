/*
 * Algoritmos e Programacao II - Projeto 2: Satelite Guara
 * Universidade Presbiteriana Mackenzie
 *
 * Integrantes:
 *   Giullia de Abbreu Carvalho - RA: 10751823
 *   Raquel da Silva Paixao     - RA: 10749434
 *
 * Modo 1: le um mapa N x M e imprime o codigo (codificacao recursiva).
 * Modo 2: le um codigo e reconstroi o mapa N x M (decodificacao recursiva),
 *         ou imprime "Codigo invalido".
 *
 * Terrenos: '^' floresta (F), '.' desmatado (D), '~' rio (R).
 * Pedaco misto: 'X' + codigos de Q1, Q2, Q3, Q4 (nessa ordem).
 * A parte de cima fica com (nl+1)/2 linhas e a da esquerda com (nc+1)/2 colunas.
 */

#include <stdio.h>
#include <string.h>

#define MAX_LADO 128
#define MAX_CODIGO (2 * MAX_LADO * MAX_LADO + 16)

static char mapa[MAX_LADO][MAX_LADO];
static char codigo[MAX_CODIGO + 1];
static int tamanho_codigo = 0;
static int posicao = 0;

static char letra_do_terreno(char terreno) {
    if (terreno == '^') return 'F';
    if (terreno == '.') return 'D';
    return 'R';
}

static char terreno_da_letra(char letra) {
    if (letra == 'F') return '^';
    if (letra == 'D') return '.';
    return '~';
}

static int letra_de_terreno_valida(char letra) {
    return letra == 'F' || letra == 'D' || letra == 'R';
}

static void ler_mapa(int nl, int nc) {
    char linha[MAX_LADO + 8];
    int i, j;
    for (i = 0; i < nl; i++) {
        if (scanf("%135s", linha) != 1) linha[0] = '\0';
        for (j = 0; j < nc; j++) {
            mapa[i][j] = (j < (int)strlen(linha)) ? linha[j] : '~';
        }
    }
}

static int ler_codigo(void) {
    int c, comprimento = 0, estourou = 0;
    while ((c = getchar()) != EOF && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) {

    }
    while (c != EOF && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        if (comprimento < MAX_CODIGO) codigo[comprimento++] = (char)c;
        else estourou = 1;
        c = getchar();
    }
    codigo[comprimento] = '\0';
    tamanho_codigo = comprimento;
    return !estourou;
}

static int pedaco_uniforme(int l0, int c0, int nl, int nc) {
    char ref = mapa[l0][c0];
    int i, j;
    for (i = l0; i < l0 + nl; i++)
        for (j = c0; j < c0 + nc; j++)
            if (mapa[i][j] != ref) return 0;
    return 1;
}

static void codificar(int l0, int c0, int nl, int nc) {
    int nl_cima, nc_esq;

    if (pedaco_uniforme(l0, c0, nl, nc)) {
        codigo[tamanho_codigo++] = letra_do_terreno(mapa[l0][c0]);
        return;
    }

    codigo[tamanho_codigo++] = 'X';
    nl_cima = (nl + 1) / 2;
    nc_esq = (nc + 1) / 2;

    codificar(l0, c0, nl_cima, nc_esq);
    if (nc > 1)
        codificar(l0, c0 + nc_esq, nl_cima, nc - nc_esq);
    if (nl > 1)
        codificar(l0 + nl_cima, c0, nl - nl_cima, nc_esq);
    if (nl > 1 && nc > 1)
        codificar(l0 + nl_cima, c0 + nc_esq, nl - nl_cima, nc - nc_esq);
}

static void preencher_pedaco(int l0, int c0, int nl, int nc, char terreno) {
    int i, j;
    for (i = l0; i < l0 + nl; i++)
        for (j = c0; j < c0 + nc; j++)
            mapa[i][j] = terreno;
}

static int decodificar(int l0, int c0, int nl, int nc) {
    char letra;
    int nl_cima, nc_esq;

    if (posicao >= tamanho_codigo) return 0;
    letra = codigo[posicao++];

    if (letra_de_terreno_valida(letra)) {
        preencher_pedaco(l0, c0, nl, nc, terreno_da_letra(letra));
        return 1;
    }
    if (letra != 'X') return 0;
    if (nl == 1 && nc == 1) return 0;

    nl_cima = (nl + 1) / 2;
    nc_esq = (nc + 1) / 2;

    if (!decodificar(l0, c0, nl_cima, nc_esq)) return 0;
    if (nc > 1 &&
        !decodificar(l0, c0 + nc_esq, nl_cima, nc - nc_esq)) return 0;
    if (nl > 1 &&
        !decodificar(l0 + nl_cima, c0, nl - nl_cima, nc_esq)) return 0;
    if (nl > 1 && nc > 1 &&
        !decodificar(l0 + nl_cima, c0 + nc_esq,
                     nl - nl_cima, nc - nc_esq)) return 0;
    return 1;
}

static void imprimir_codigo(void) {
    codigo[tamanho_codigo] = '\0';
    printf("Codigo: %s\n", codigo);
}

static void imprimir_mapa(int nl, int nc) {
    int i, j;
    for (i = 0; i < nl; i++) {
        for (j = 0; j < nc; j++) putchar(mapa[i][j]);
        putchar('\n');
    }
}

static void imprimir_invalido(void) {
    printf("Codigo invalido\n");
}

int main(void) {
    int modo, nl, nc;

    if (scanf("%d", &modo) != 1) return 0;
    if (scanf("%d %d", &nl, &nc) != 2) return 0;
    if (nl < 1 || nc < 1 || nl > MAX_LADO || nc > MAX_LADO) return 0;

    if (modo == 1) {
        ler_mapa(nl, nc);
        tamanho_codigo = 0;
        codificar(0, 0, nl, nc);
        imprimir_codigo();
    } else if (modo == 2) {
        posicao = 0;
        if (ler_codigo() && decodificar(0, 0, nl, nc) && posicao == tamanho_codigo)
            imprimir_mapa(nl, nc);
        else
            imprimir_invalido();
    }
    return 0;
}
