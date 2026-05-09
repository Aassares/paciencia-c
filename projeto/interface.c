#include <stdio.h>
#include "interface.h"
#include "jogoGolf.h"
#include "jogoSSimon.h"

/* ==================================================================
 * TABELA DE EMOJIS DAS CARTAS
 * Linhas: naipes (OUROS, COPAS, ESPADAS, PAUS).
 * Colunas: valores 1..13 (índice 0 fica vazio porque AS=1).
 * ================================================================== */

static const char* CARTA_EMOJI[4][14] = {
    /* OUROS */
    {"", "\U0001F0C1", "\U0001F0C2", "\U0001F0C3", "\U0001F0C4",
         "\U0001F0C5", "\U0001F0C6", "\U0001F0C7", "\U0001F0C8",
         "\U0001F0C9", "\U0001F0CA", "\U0001F0CB", "\U0001F0CD",
         "\U0001F0CE"},
    /* COPAS */
    {"", "\U0001F0B1", "\U0001F0B2", "\U0001F0B3", "\U0001F0B4",
         "\U0001F0B5", "\U0001F0B6", "\U0001F0B7", "\U0001F0B8",
         "\U0001F0B9", "\U0001F0BA", "\U0001F0BB", "\U0001F0BD",
         "\U0001F0BE"},
    /* ESPADAS */
    {"", "\U0001F0A1", "\U0001F0A2", "\U0001F0A3", "\U0001F0A4",
         "\U0001F0A5", "\U0001F0A6", "\U0001F0A7", "\U0001F0A8",
         "\U0001F0A9", "\U0001F0AA", "\U0001F0AB", "\U0001F0AD",
         "\U0001F0AE"},
    /* PAUS */
    {"", "\U0001F0D1", "\U0001F0D2", "\U0001F0D3", "\U0001F0D4",
         "\U0001F0D5", "\U0001F0D6", "\U0001F0D7", "\U0001F0D8",
         "\U0001F0D9", "\U0001F0DA", "\U0001F0DB", "\U0001F0DD",
         "\U0001F0DE"}
};

/* Cor ANSI para cartas vermelhas (OUROS / COPAS) ou pretas. */
static void corVermelha(void) { printf("\033[31m"); }
static void corPreta(void)    { printf("\033[90m"); }
static void resetCor(void)    { printf("\033[0m");  }

/* Imprime uma carta — visível ou virada para baixo — com cor. */
void mostrarCarta(Carta c) {
    if (cartaVisivel(c) == 1) {
        if (c.naipe == OUROS || c.naipe == COPAS) corVermelha();
        else                                      corPreta();
        printf("  %s  ", CARTA_EMOJI[c.naipe][c.valor]);
        resetCor();
    } else {
        printf("\033[38;5;208m  \U0001F0A0  \033[0m");
    }
}

/* ==================================================================
 * GOLF — banner e tabuleiro
 * ================================================================== */

void temaGolf(void) {
    printf("-------------------------------------\n");
    printf("\033[31m      ####   ####  #      ####       \n");
    printf("      #      #    # #     #          \n");
    printf("      #  ##  #    # #      ####      \n");
    printf("      #    # #    # #     #          \n");
    printf("       ####   ####  ##### #         \033[0m\n");
    printf("-------------------------------------\n");
}

/* Imprime uma linha do tabuleiro do Golf (todas as 7 colunas). */
static void imprimirLinhaGolf(Carta jogo[COLUNAS][LINHAS], int l) {
    printf("|");
    for (int n = 0; n < COLUNAS; n++) {
        mostrarCarta(jogo[n][l]);
    }
    printf("|\n");
}

void mostrarJogo(Carta fora, Carta jogo[COLUNAS][LINHAS]) {
    putchar('\n');
    printf("-------------------------------------\n");
    printf("|  0 -- 1 -- 2 -- 3 -- 4 -- 5 -- 6  |\n");
    printf("|                                   |\n");
    for (int i = 0; i < LINHAS; i++) {
        imprimirLinhaGolf(jogo, i);
    }
    printf("|                                   |\n");
    printf("-------------------------------------\n\n");
    printf("Carta Fora:");
    mostrarCarta(fora);
    putchar('\n');
}

/* ==================================================================
 * SIMPLE SIMON — banner e tabuleiro
 * ================================================================== */

void temaSSimon(void) {
    printf("\n");
    printf("------------------------------------------------------------------------\n");
    printf("\033[31m  ####  ###  #   # ####  #     #####      ####  ###  #   #  ####  #   #\n");
    printf(" #       #   ## ## #   # #     #         #       #   ## ## #    # ##  #\n");
    printf("  ###    #   # # # ####  #     ####       ###    #   # # # #    # # # #\n");
    printf("     #   #   #   # #     #     #             #   #   #   # #    # #  ##\n");
    printf(" ####   ###  #   # #     ##### #####     ####   ###  #   #  ####  #   #\033[0m\n");
    printf("------------------------------------------------------------------------\n");
}

void escolhaColunas(int *destino, int *numCartas) {
    printf("Escolha a coluna de destino (0 a 9): ");
    if (scanf("%d", destino) != 1) *destino = -1;
    printf("Quantas cartas quer mover? ");
    if (scanf("%d", numCartas) != 1) *numCartas = 0;
}

void temaFundacoes(Carta fundacoes[4]) {
    printf("                        Fundacoes: ");
    for (int i = 0; i < 4; i++) {
        if (fundacoes[i].valor == AS) {
            printf("[\U0001F0A0] ");
        } else {
            printf("[ ] ");
        }
    }
}

int calculaAlturaMaxColuna(Carta matriz[SCOLUNAS][52]) {
    int max = 0;
    for (int c = 0; c < SCOLUNAS; c++) {
        int h = contaCartasColuna(matriz, c);
        if (h > max) max = h;
    }
    return max;
}

void linhaSSimon(Carta matriz[SCOLUNAS][52], int l) {
    for (int c = 0; c < SCOLUNAS; c++) {
        if (l < contaCartasColuna(matriz, c)) {
            printf("  ");
            mostrarCarta(matriz[c][l]);
        } else {
            printf("       ");
        }
    }
    printf("\n");
}

void mostrarTabuleiroSSimon(Carta matriz[SCOLUNAS][52], Carta fundacoes[4]) {
    int hMax = calculaAlturaMaxColuna(matriz);
    temaFundacoes(fundacoes);
    printf("\n------------------------------------------------------------------------\n");
    printf("-   0      1      2      3      4      5      6      7      8      9   -\n");
    printf("------------------------------------------------------------------------\n\n");
    for (int l = 0; l < hMax; l++) {
        linhaSSimon(matriz, l);
    }
    printf("\n");
}

/* Mensagem final do Simple Simon — vitória, derrota ou saída. */
void fraseFimJogo(Carta matriz[SCOLUNAS][52], Carta fundacoes[4], int origem) {
    if (verificarVitoria(fundacoes)) {
        printf("Parabens! Venceste o jogo!\n");
    } else if (fimJogoS(matriz) && origem != 10) {
        printf("Perdeste o jogo! Nao existem mais jogadas possiveis.\n");
    } else if (origem == 10) {
        printf("Jogo interrompido pelo jogador. Ate a proxima!\n");
    }
}
