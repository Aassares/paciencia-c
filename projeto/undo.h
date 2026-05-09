#ifndef UNDO_H
#define UNDO_H

#include "pilha.h"

/* ------------------------------------------------------------------
 * Módulo: undo
 * Mantém uma pilha de estados de jogo para suportar a operação de
 * desfazer (undo). Cada novo estado guardado vai para o topo; o
 * restauro retira do topo.
 * ------------------------------------------------------------------ */

#define MAX_UNDO 100

typedef struct {
    EstadoJogo estados[MAX_UNDO];
    int topo;   /* índice do próximo slot livre; 0 significa vazio */
} Historico;

/* Coloca o histórico em estado inicial vazio. */
void inicializarHistorico(Historico *h);

/* Empilha o estado actual. Devolve 1 se ok, 0 se cheio. */
int guardarEstado(Historico *h, EstadoJogo *e);

/* Desempilha o último estado, copiando-o para *e. Devolve 1 se ok,
 * 0 se o histórico estava vazio. */
int restaurarEstado(Historico *h, EstadoJogo *e);

/* Predicado de conveniência: 1 se vazio, 0 caso contrário. */
int historicoVazio(Historico *h);

#endif
