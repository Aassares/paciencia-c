#ifndef REGRAS_H
#define REGRAS_H

#include "carta.h"

/* ------------------------------------------------------------------
 * Módulo: regras
 * Representa uma regra MOV ou AUTO lida de um ficheiro .paciencia.
 * Cada campo desta estrutura corresponde a uma flag da DSL descrita
 * no enunciado. Os caracteres minúsculos referem-se à sequência a
 * mover; os maiúsculos referem-se à relação com o topo do destino.
 * ------------------------------------------------------------------ */

typedef struct {
    char tipo_origem[20];
    char tipo_destino[20];

    /* Estrutura da sequência. */
    int permite_sequencia; /* '+': permite mover mais que uma carta    */
    int ordem;             /* '[' = -1 (decr), ']' = 1 (cresc), 0 nada */

    /* Valor relativo ao destino. */
    int valor;             /* '<' = -1, '>' = 1, '~' = 2, 0 nada       */

    /* Naipe / cor (caracteres da DSL ou 0). */
    char naipe;            /* 'm','M','x','X' ou 0                     */
    char cor;              /* 'c','C','d','D' ou 0                     */

    /* Estado do destino. */
    int destino_vazio;     /* 'V': destino tem de estar vazio          */

    /* Cartas especiais na sequência. */
    char carta_as;         /* 'a' = topo é Ás, 'A' = fundo é Ás        */
    char carta_rei;        /* 'k' = topo é Rei, 'K' = fundo é Rei      */

    /* Sem restrições. */
    int sem_restricoes;    /* '*': sempre permitido                    */
} RegraMovimento;

/* Valida que a sequência seq[0..n-1] respeita a ordem, naipe e cor
 * exigidas pela regra. seq[0] é o topo; seq[n-1] é o fundo. */
int validarSequencia(Carta *seq, int n, RegraMovimento *r);

/* Valida a relação entre a carta a colocar e a carta no topo do destino. */
int validarRelacaoDestino(Carta topo_seq, Carta topo_dest, RegraMovimento *r, int dest_vazio);

/* Valida se as cartas Ás/Rei estão na posição certa (topo ou fundo). */
int validarCartaEspecial(Carta *seq, int n, RegraMovimento *r);

#endif
