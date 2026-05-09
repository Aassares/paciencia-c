#ifndef SAVELOAD_H
#define SAVELOAD_H

#include "dsl.h"
#include "pilha.h"

/* ------------------------------------------------------------------
 * Módulo: saveload
 * Implementa a serialização de jogos no formato descrito no
 * enunciado:
 *   linha 1 : nome do ficheiro da paciência
 *   linha n+1: cartas da n-ésima pilha (fundo->topo, separadas por
 *              espaços), uma linha por pilha
 * Cartas no formato <valor><naipe> com:
 *   <valor>: A,2,...,10,J,Q,K
 *   <naipe>: C(Paus), D(Ouros), H(Copas), S(Espadas)
 * ------------------------------------------------------------------ */

/* Grava o estado actual num ficheiro. */
void salvarJogo(const char* filename, Paciencia* p,
                Pilha pilhas[], int num);

/* Carrega o estado a partir de um ficheiro. Devolve um EstadoJogo
 * preenchido (alocado com calloc; o chamador liberta) e escreve em
 * *nome_paciencia o nome do ficheiro .paciencia indicado na 1.ª
 * linha. Devolve NULL em caso de erro. */
EstadoJogo* carregarJogo(const char* filename, Paciencia *p,
                         char *nome_paciencia, int tamanho_buffer);

#endif
