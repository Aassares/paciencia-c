#include <stdlib.h>
#include <time.h>
#include "baralho.h"

/* ------------------------------------------------------------------
 * Implementação do módulo baralho.
 * Para manter cada função abaixo dos 15 statements, separámos a
 * geração de "1 baralho" da junção de "n baralhos".
 * ------------------------------------------------------------------ */

/* Preenche posições [inicio .. inicio+51] com um baralho ordenado.
 * Usado internamente por criarBaralhoMultiplo. */
static void gerarUmBaralho(Carta *destino, int inicio) {
    int k = inicio;
    for (Naipe n = OUROS; n <= PAUS; n++) {
        for (Valor v = AS; v <= REI; v++) {
            destino[k] = criarCarta(v, n);
            k++;
        }
    }
}

/* Cria um baralho composto por num_baralhos cópias das 52 cartas. */
void criarBaralhoMultiplo(Baralho *b, int num_baralhos) {
    int n = (num_baralhos < 1) ? 1 : num_baralhos;
    if (n > MAX_BARALHOS) {
        n = MAX_BARALHOS;
    }
    b->num_baralhos = n;
    b->topo = 52 * n;
    for (int i = 0; i < n; i++) {
        gerarUmBaralho(b->cartas, 52 * i);
    }
}

/* Versão clássica: 1 baralho de 52 cartas. */
void criarBaralho(Baralho *b) {
    criarBaralhoMultiplo(b, 1);
}

/* Embaralha in place pelo algoritmo de Fisher-Yates. srand é chamado
 * apenas uma vez por programa para evitar sementes repetidas. */
void baralhar(Baralho *b) {
    static int semente_iniciada = 0;
    if (semente_iniciada == 0) {
        srand((unsigned int) time(NULL));
        semente_iniciada = 1;
    }
    for (int i = b->topo - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carta tmp = b->cartas[i];
        b->cartas[i] = b->cartas[j];
        b->cartas[j] = tmp;
    }
}
