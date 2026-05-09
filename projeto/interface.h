#ifndef INTERFACE_H
#define INTERFACE_H

#include "carta.h"
#include "baralho.h"

/* ------------------------------------------------------------------
 * Módulo: interface
 * Centraliza toda a saída para o terminal: emojis das cartas, cores,
 * cabeçalhos dos jogos e impressão de tabuleiros. Esta separação é
 * estrita: módulos de lógica (jogoGolf, jogoSSimon, motor, pilha,
 * regras...) não imprimem nada por si próprios.
 *
 * Para evitar dependências circulares com jogoGolf.h e jogoSSimon.h,
 * este header expõe apenas o que o motor universal precisa. As
 * funções específicas dos jogos da Fase 2 (mostrarJogo do Golf,
 * mostrarTabuleiroSSimon do Simple Simon) estão declaradas
 * directamente em interface.c e prototipadas onde são usadas.
 * ------------------------------------------------------------------ */

/* Constante partilhada: largura do tabuleiro do Simple Simon. */
#define SCOLUNAS 10

/* Imprime uma única carta, respeitando visibilidade e cores. */
void mostrarCarta(Carta c);

/* Cabeçalhos / temas de cada jogo. */
void temaGolf(void);
void temaSSimon(void);

/* Pede destino e número de cartas ao utilizador (Simple Simon). */
void escolhaColunas(int *destino, int *numCartas);

/* Imprime o estado das fundações do Simple Simon. */
void temaFundacoes(Carta fundacoes[4]);

/* Imprime a faixa de cartas correspondente à linha l do tabuleiro
 * do Simple Simon. Útil quer no jogo dedicado quer noutros contextos. */
void linhaSSimon(Carta matriz[SCOLUNAS][52], int l);

/* Calcula a coluna mais alta do Simple Simon. */
int calculaAlturaMaxColuna(Carta matriz[SCOLUNAS][52]);

#endif
