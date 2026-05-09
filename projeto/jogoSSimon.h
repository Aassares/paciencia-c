#ifndef JOGOSSIMON_H
#define JOGOSSIMON_H

#include "carta.h"
#include "baralho.h"
#include "interface.h"

/* ------------------------------------------------------------------
 * Módulo: jogoSSimon
 * Implementa a paciência Simple Simon da Fase 2.
 * ------------------------------------------------------------------ */

#define SMAX_CARTAS 52

int  compararCartasSS(Carta c1, Carta c2);
int  sequenciaDescendenteMesmoNaipe(Carta* cartas, int num);
int  contaCartasColuna(Carta matriz[SCOLUNAS][SMAX_CARTAS], int coluna);
Carta* obterCartaTopo(Carta matriz[SCOLUNAS][SMAX_CARTAS], int coluna);

void tabuleiroInvisivel(Carta matriz[SCOLUNAS][52]);
void tabuleiro(Baralho *b, Carta matriz[SCOLUNAS][SMAX_CARTAS]);
void inicializarFundacao(Carta c, Carta fundacoes[4]);
void inicializarJogoSSimon(Baralho *b, Carta matriz[SCOLUNAS][SMAX_CARTAS],
                           Carta fundacoes[4]);

int  verificarJogadaValida(Carta matriz[SCOLUNAS][SMAX_CARTAS],
                           int origem, int destino);
int  moverCartas(Carta matriz[SCOLUNAS][SMAX_CARTAS],
                 int origem, int destino, int numCartas);

int  verificarSequenciaCompleta(Carta matriz[SCOLUNAS][SMAX_CARTAS]);
int  moverParaFundacao(Carta matriz[SCOLUNAS][SMAX_CARTAS], Carta fundacoes[4]);
int  verificarVitoria(Carta fundacoes[4]);

int  processarJogadaSSimon(Carta matriz[SCOLUNAS][52], Carta fundacoes[4],
                           int origem, int destino, int numcartas);
int  fimJogoS(Carta matriz[SCOLUNAS][52]);

void jogoSSimon(void);

/* Funções de apresentação específicas (declaradas aqui para evitar
 * dependências circulares no interface.h). */
void mostrarTabuleiroSSimon(Carta matriz[SCOLUNAS][52], Carta fundacoes[4]);
void fraseFimJogo(Carta matriz[SCOLUNAS][52], Carta fundacoes[4], int origem);

#endif
