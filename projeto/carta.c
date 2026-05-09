#include "carta.h"

/* ------------------------------------------------------------------
 * Implementação do módulo carta. Todas as funções são triviais e
 * cumprem amplamente os limites de complexidade e linhas.
 * ------------------------------------------------------------------ */

/* Cria uma carta com o valor e naipe pedidos. Por omissão a carta
 * nasce visível; quem precisa de cartas tapadas vira-as depois. */
Carta criarCarta(Valor valor, Naipe naipe) {
    Carta c;
    c.valor = valor;
    c.naipe = naipe;
    c.visivel = 1;
    return c;
}

/* Devolve o estado de visibilidade da carta. */
int cartaVisivel(Carta c) {
    return c.visivel;
}

/* Devolve o valor numérico da carta (1..13). */
int valorCarta(Carta c) {
    return c.valor;
}

/* Devolve o naipe da carta. */
int naipeCarta(Carta c) {
    return c.naipe;
}

/* Compara dois valores: 1 se a diferença é +1 ou -1, 0 caso contrário. */
int compararCarta(Carta c1, Carta c2) {
    int v1 = valorCarta(c1);
    int v2 = valorCarta(c2);
    return (v1 == v2 + 1 || v1 == v2 - 1);
}

/* Vira a carta para cima. */
void virarCarta(Carta *c) {
    c->visivel = 1;
}
