#ifndef JOGOGOLF_H
#define JOGOGOLF_H

#include "carta.h"
#include "baralho.h"

/* ------------------------------------------------------------------
 * Módulo: jogoGolf
 * Implementa a paciência Golf da Fase 2 (lógica + ciclo principal).
 * Usa o módulo interface para a apresentação.
 * ------------------------------------------------------------------ */

#define COLUNAS 7
#define LINHAS  5

/* Distribui 35 cartas pelo tabuleiro 7x5. */
void distribuir(Baralho *b, Carta jogo[COLUNAS][LINHAS]);

/* Tenta jogar a carta visível mais baixa da coluna como nova "fora".
 * Devolve 1 se conseguiu, 0 caso contrário. */
int fazerJogada(int coluna, Carta *fora, Carta jogo[COLUNAS][LINHAS]);

/* Verifica se todas as cartas no topo de cada coluna estão tapadas
 * (tabuleiro vazio do ponto de vista do jogador). */
int verificaVitoriaJogo(Carta jogo[COLUNAS][LINHAS]);

/* Verifica se ainda existe alguma jogada possível com a carta fora actual. */
int verificaSeHaJogadas(Carta fora, Carta jogo[COLUNAS][LINHAS]);

/* Inicializa baralho, distribuição e carta inicial fora. */
void inicializarJogo(Baralho *b, Carta *fora, Carta jogo[COLUNAS][LINHAS]);

/* Processa a opção do utilizador: 0..6 jogar coluna, 7 comprar, 9 sair. */
void processaJogada(int c, Baralho *b, Carta *fora, Carta jogo[COLUNAS][LINHAS]);

/* Devolve 1 se o jogo terminou (vitória ou sem jogadas), 0 caso contrário. */
int fimDoJogo(Baralho *b, Carta fora, Carta jogo[COLUNAS][LINHAS]);

/* Ciclo principal do Golf. */
void jogoGolf(void);

/* Imprime o tabuleiro do Golf e a carta fora. Usa mostrarCarta da
 * interface; está aqui porque é específico deste jogo. */
void mostrarJogo(Carta fora, Carta jogo[COLUNAS][LINHAS]);

#endif
