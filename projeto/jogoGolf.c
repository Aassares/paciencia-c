#include <stdio.h>
#include <locale.h>
#include "jogoGolf.h"
#include "interface.h"

/* ==================================================================
 * DISTRIBUIÇÃO E JOGADA
 * ================================================================== */

/* Distribui 7x5 = 35 cartas no tabuleiro. As cartas entram na ordem
 * em que estão no topo do baralho. */
void distribuir(Baralho *b, Carta jogo[COLUNAS][LINHAS]) {
    for (int i = 0; i < LINHAS; i++) {
        for (int n = 0; n < COLUNAS; n++) {
            jogo[n][i] = b->cartas[--b->topo];
        }
    }
}

/* Encontra o índice da linha onde está a carta visível mais baixa
 * (a "do topo" do ponto de vista do jogador). Devolve -1 se nenhuma. */
static int encontrarTopoVisivel(int coluna, Carta jogo[COLUNAS][LINHAS]) {
    for (int i = LINHAS - 1; i >= 0; i--) {
        if (cartaVisivel(jogo[coluna][i])) return i;
    }
    return -1;
}

int fazerJogada(int coluna, Carta *fora, Carta jogo[COLUNAS][LINHAS]) {
    int i = encontrarTopoVisivel(coluna, jogo);
    if (i < 0) return 0;
    if (compararCarta(jogo[coluna][i], *fora) == 0) return 0;
    *fora = jogo[coluna][i];
    jogo[coluna][i].visivel = 0;
    if (i > 0) virarCarta(&jogo[coluna][i - 1]);
    return 1;
}

/* ==================================================================
 * CONDIÇÕES DE FIM DE JOGO
 * ================================================================== */

int verificaVitoriaJogo(Carta jogo[COLUNAS][LINHAS]) {
    int vitoria = 1;
    for (int i = 0; i < COLUNAS && vitoria == 1; i++) {
        if (cartaVisivel(jogo[i][0])) vitoria = 0;
    }
    return vitoria;
}

/* Verifica numa coluna se a sua carta visível mais baixa pode ser
 * jogada com a carta fora. */
static int colunaTemJogada(int j, Carta fora, Carta jogo[COLUNAS][LINHAS]) {
    int i = encontrarTopoVisivel(j, jogo);
    if (i < 0) return 0;
    return compararCarta(fora, jogo[j][i]);
}

int verificaSeHaJogadas(Carta fora, Carta jogo[COLUNAS][LINHAS]) {
    int ha = 0;
    for (int j = 0; j < COLUNAS && ha == 0; j++) {
        if (colunaTemJogada(j, fora, jogo)) ha = 1;
    }
    return ha;
}

/* ==================================================================
 * INICIALIZAÇÃO E CICLO PRINCIPAL
 * ================================================================== */

void inicializarJogo(Baralho *b, Carta *fora, Carta jogo[COLUNAS][LINHAS]) {
    setlocale(LC_ALL, "pt_PT.UTF-8");
    criarBaralho(b);
    baralhar(b);
    distribuir(b, jogo);
    *fora = b->cartas[--b->topo];
    virarCarta(fora);
}

/* Comprar do baralho (opção 7). */
static void comprarCarta(Baralho *b, Carta *fora) {
    if (b->topo > 0) {
        *fora = b->cartas[--b->topo];
        virarCarta(fora);
    } else {
        printf("O baralho esta vazio!\n");
    }
}

/* Tenta jogar uma coluna válida (0..6). */
static void tentarJogarColuna(int c, Carta *fora, Carta jogo[COLUNAS][LINHAS]) {
    if (fazerJogada(c, fora, jogo) == 0) {
        printf("Jogada impossivel! Tente de novo.\n");
    }
}

void processaJogada(int c, Baralho *b, Carta *fora, Carta jogo[COLUNAS][LINHAS]) {
    if (c == 7) {
        comprarCarta(b, fora);
    } else if (c >= 0 && c <= 6) {
        tentarJogarColuna(c, fora, jogo);
    } else if (c != 9) {
        printf("Opcao invalida!\n");
    }
}

int fimDoJogo(Baralho *b, Carta fora, Carta jogo[COLUNAS][LINHAS]) {
    if (verificaVitoriaJogo(jogo)) {
        printf("Parabens, venceste o jogo!\n");
        return 1;
    }
    if (verificaSeHaJogadas(fora, jogo) == 0 && b->topo == 0) {
        printf("Fim do jogo! Nao tens mais jogadas/cartas possiveis.\n");
        return 1;
    }
    return 0;
}

/* Lê uma jogada e processa-a. Devolve a opção lida (para o ciclo
 * principal saber se foi pedido para sair). */
static int turnoGolf(Baralho *b, Carta *fora, Carta jogo[COLUNAS][LINHAS]) {
    mostrarJogo(*fora, jogo);
    if (fimDoJogo(b, *fora, jogo)) return 9;
    int c = 0;
    printf("Cartas para comprar: %2d\n", b->topo);
    printf("Selecione coluna (0-6), 7 para comprar, 9 para sair: ");
    if (scanf("%d", &c) != 1) c = 9;
    processaJogada(c, b, fora, jogo);
    return c;
}

void jogoGolf(void) {
    Baralho b;
    Carta fora;
    Carta jogo[COLUNAS][LINHAS];
    int c = 0;
    inicializarJogo(&b, &fora, jogo);
    while (c != 9) {
        c = turnoGolf(&b, &fora, jogo);
    }
}
