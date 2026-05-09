#ifndef CARTA_H
#define CARTA_H

/* ------------------------------------------------------------------
 * Módulo: carta
 * Define os tipos básicos do baralho — Valor, Naipe e Carta — e as
 * operações elementares sobre cartas individuais.
 * ------------------------------------------------------------------ */

/* Valores possíveis de uma carta. AS começa em 1 para coincidir com
 * a numeração natural usada nos arrays e na DSL. */
typedef enum {
    AS = 1,
    DOIS,
    TRES,
    QUATRO,
    CINCO,
    SEIS,
    SETE,
    OITO,
    NOVE,
    DEZ,
    VALETE, /* 11 */
    DAMA,   /* 12 */
    REI     /* 13 */
} Valor;

/* Naipes. A ordem é mantida para ser consistente com a tabela de
 * caracteres Unicode em interface.c. */
typedef enum {
    OUROS,
    COPAS,
    ESPADAS,
    PAUS
} Naipe;

/* Uma carta junta valor, naipe e estado de visibilidade. visivel=1
 * significa que a carta está virada para cima; 0 está virada para baixo. */
typedef struct {
    Valor valor;
    Naipe naipe;
    int visivel;
} Carta;

/* Construtor: devolve uma carta com o valor e naipe dados, já visível. */
Carta criarCarta(Valor valor, Naipe naipe);

/* Predicado: devolve 1 se a carta está virada para cima, 0 caso contrário. */
int cartaVisivel(Carta c);

/* Acessores simples. */
int valorCarta(Carta c);
int naipeCarta(Carta c);

/* Compara duas cartas. Devolve 1 se os valores diferem em exactamente
 * uma unidade (em qualquer direcção); 0 caso contrário. Usado no Golf. */
int compararCarta(Carta c1, Carta c2);

/* Vira a carta para cima (in place). */
void virarCarta(Carta *c);

#endif
