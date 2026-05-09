#include <string.h>
#include "undo.h"

/* ------------------------------------------------------------------
 * Implementação simples por array. Cada estado é uma cópia profunda
 * do EstadoJogo (memcpy basta porque não há ponteiros lá dentro).
 * ------------------------------------------------------------------ */

void inicializarHistorico(Historico *h) {
    h->topo = 0;
}

int guardarEstado(Historico *h, EstadoJogo *e) {
    if (h->topo >= MAX_UNDO) return 0;
    memcpy(&h->estados[h->topo], e, sizeof(EstadoJogo));
    h->topo++;
    return 1;
}

int restaurarEstado(Historico *h, EstadoJogo *e) {
    if (h->topo <= 0) return 0;
    h->topo--;
    memcpy(e, &h->estados[h->topo], sizeof(EstadoJogo));
    return 1;
}

int historicoVazio(Historico *h) {
    return h->topo == 0;
}
