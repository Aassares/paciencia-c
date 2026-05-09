#ifndef BARALHO_H
#define BARALHO_H

#include "carta.h"

/* ------------------------------------------------------------------
 * Módulo: baralho
 * Representa um conjunto de cartas (1 ou mais baralhos físicos) e as
 * operações de criar, baralhar e retirar cartas do topo.
 *
 * O dimensionamento foi alargado para suportar o comando DSL
 * "BARALHOS n" (Fase 3): MAX_CARTAS_TOTAL = 52 * MAX_BARALHOS.
 * ------------------------------------------------------------------ */

#define MAX_BARALHOS       4
#define MAX_CARTAS_TOTAL   (52 * MAX_BARALHOS)

typedef struct {
    Carta cartas[MAX_CARTAS_TOTAL];
    int topo;             /* nº de cartas actualmente no baralho */
    int num_baralhos;     /* quantos baralhos físicos foram juntados */
} Baralho;

/* Cria um baralho ordenado com num_baralhos cópias das 52 cartas.
 * Para num_baralhos = 1 obtém-se o baralho clássico. */
void criarBaralhoMultiplo(Baralho *b, int num_baralhos);

/* Atalho de retrocompatibilidade: equivalente a criarBaralhoMultiplo(b,1). */
void criarBaralho(Baralho *b);

/* Embaralha as cartas existentes no baralho usando Fisher-Yates. */
void baralhar(Baralho *b);

#endif
