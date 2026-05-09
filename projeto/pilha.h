#ifndef PILHA_H
#define PILHA_H

#include "carta.h"
#include "dsl.h"
#include "baralho.h"

/* ------------------------------------------------------------------
 * Módulo: pilha
 * Representa o estado dinâmico do tabuleiro do motor universal.
 * Cada Pilha tem o seu tipo (TAB, FUND, ...), as suas cartas e as
 * propriedades de visibilidade e capacidade copiadas do TipoPilha.
 * ------------------------------------------------------------------ */

#define MAX_CARTAS_PILHA  208   /* 4 baralhos = 208 cartas, pior caso */
#define MAX_PILHAS        50

typedef struct {
    char  tipo[20];                      /* nome do TipoPilha */
    Carta cartas[MAX_CARTAS_PILHA];      /* cartas[0]=fundo; n-1=topo */
    int   num_cartas;
    int   visibilidade;                  /* 0, 1 ou 2 (ver TipoPilha) */
    int   max_cartas;                    /* -1 sem limite, ou nº max  */
} Pilha;

/* Estado completo: array de pilhas mais o número usado. */
typedef struct {
    Pilha pilhas[MAX_PILHAS];
    int   num_pilhas;
} EstadoJogo;

/* Inicialização e libertação. */
EstadoJogo* criarEstadoJogo(Paciencia *p, Baralho *b);
void        liberarEstadoJogo(EstadoJogo *e);

/* Acesso. */
Carta* topoP(Pilha *p);
int    numCartasTipo(EstadoJogo *e, const char *tipo);

/* Movimento e validação. */
int jogadaValida(EstadoJogo *e, Paciencia *p, int idx_orig, int idx_dest, int n);
int moverCartasEntrePilhas(EstadoJogo *e, int idx_orig, int idx_dest, int n);

/* Auto movimentos e vitória. */
int aplicarAutoMovimentos(EstadoJogo *e, Paciencia *p);
int verificarVitoriaEstado(EstadoJogo *e, Paciencia *p);

/* Recalcula a visibilidade das cartas de uma pilha conforme o seu
 * campo visibilidade. Útil após o load. */
void aplicarVisibilidadePilha(Pilha *pl);

/* Devolve o índice do TipoPilha com o nome dado, ou -1 se não existir. */
int encontrarIndiceTipo(Paciencia *p, const char *nome);

#endif
