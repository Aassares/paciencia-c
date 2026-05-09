#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"
#include "regras.h"

/* ==================================================================
 * AUXILIARES
 * ================================================================== */

/* Procura o índice do TipoPilha cujo nome bate com o argumento. */
int encontrarIndiceTipo(Paciencia *p, const char *nome) {
    int idx = -1;
    for (int i = 0; i < p->num_tipos && idx == -1; i++) {
        if (strcmp(p->tipos[i].nome, nome) == 0) idx = i;
    }
    return idx;
}

/* Define a visibilidade de uma carta numa pilha conforme o modo:
 *   2 = todas visíveis; 0 = todas tapadas; 1 = só a do topo visível. */
static void aplicarVisibilidadeCarta(Pilha *pl, int i) {
    if (pl->visibilidade == 2) {
        pl->cartas[i].visivel = 1;
    } else if (pl->visibilidade == 0) {
        pl->cartas[i].visivel = 0;
    } else if (pl->visibilidade == 1) {
        pl->cartas[i].visivel = (i == pl->num_cartas - 1) ? 1 : 0;
    }
}

void aplicarVisibilidadePilha(Pilha *pl) {
    for (int i = 0; i < pl->num_cartas; i++) {
        aplicarVisibilidadeCarta(pl, i);
    }
}

/* ==================================================================
 * CRIAÇÃO DO ESTADO INICIAL
 * ================================================================== */

/* Configura uma pilha vazia a partir de um INIT e do TipoPilha
 * correspondente. */
static void configurarPilha(Pilha *pl, Paciencia *p, const char *tipo) {
    strcpy(pl->tipo, tipo);
    pl->num_cartas = 0;
    int idx = encontrarIndiceTipo(p, tipo);
    if (idx >= 0) {
        pl->visibilidade = p->tipos[idx].visibilidade;
        pl->max_cartas   = p->tipos[idx].max_cartas;
    } else {
        pl->visibilidade = 2;
        pl->max_cartas   = -1;
    }
}

/* Coloca n cartas do topo do baralho na pilha. */
static void encherPilhaInicial(Pilha *pl, Baralho *b, int n) {
    for (int j = 0; j < n && b->topo > 0; j++) {
        pl->cartas[pl->num_cartas++] = b->cartas[--b->topo];
    }
    aplicarVisibilidadePilha(pl);
}

EstadoJogo* criarEstadoJogo(Paciencia *p, Baralho *b) {
    EstadoJogo *e = calloc(1, sizeof(EstadoJogo));
    if (e != NULL) {
        e->num_pilhas = p->num_inits;
        for (int i = 0; i < p->num_inits; i++) {
            configurarPilha(&e->pilhas[i], p, p->inits[i].tipo_pilha);
            encherPilhaInicial(&e->pilhas[i], b, p->inits[i].num_cartas);
        }
    }
    return e;
}

void liberarEstadoJogo(EstadoJogo *e) {
    if (e != NULL) free(e);
}

/* ==================================================================
 * ACESSO
 * ================================================================== */

Carta* topoP(Pilha *p) {
    if (p->num_cartas == 0) return NULL;
    return &p->cartas[p->num_cartas - 1];
}

int numCartasTipo(EstadoJogo *e, const char *tipo) {
    int total = 0;
    for (int i = 0; i < e->num_pilhas; i++) {
        if (strcmp(e->pilhas[i].tipo, tipo) == 0) {
            total += e->pilhas[i].num_cartas;
        }
    }
    return total;
}

/* ==================================================================
 * VALIDAÇÃO DE JOGADA
 * ================================================================== */

/* Constrói no array seq a sequência a mover, com seq[0] = topo da
 * sequência (a carta mais perto do topo da pilha). */
static void construirSequencia(Carta *seq, Pilha *orig, int n) {
    int inicio = orig->num_cartas - n;
    for (int i = 0; i < n; i++) {
        seq[i] = orig->cartas[inicio + (n - 1 - i)];
    }
}

/* Determina se uma regra concreta autoriza o movimento. */
static int regraPermite(RegraMovimento *r, Pilha *dest, Carta *seq, int n) {
    if (r->sem_restricoes == 1) return 1;
    if (r->permite_sequencia == 0 && n > 1) return 0;
    if (validarSequencia(seq, n, r) == 0) return 0;
    if (validarCartaEspecial(seq, n, r) == 0) return 0;

    int dest_vazio = (dest->num_cartas == 0);
    Carta topo_dest;
    if (dest_vazio == 0) {
        topo_dest = dest->cartas[dest->num_cartas - 1];
    } else {
        topo_dest = (Carta){0, 0, 0};
    }
    return validarRelacaoDestino(seq[0], topo_dest, r, dest_vazio);
}

/* Validações estruturais antes de testar regras. */
static int validacoesBasicas(EstadoJogo *e, int idx_orig, int idx_dest, int n) {
    if (idx_orig == idx_dest) return 0;
    if (idx_orig < 0 || idx_orig >= e->num_pilhas) return 0;
    if (idx_dest < 0 || idx_dest >= e->num_pilhas) return 0;
    Pilha *orig = &e->pilhas[idx_orig];
    Pilha *dest = &e->pilhas[idx_dest];
    if (n <= 0 || n > orig->num_cartas) return 0;
    if (dest->max_cartas != -1 && dest->num_cartas + n > dest->max_cartas) return 0;
    return 1;
}

int jogadaValida(EstadoJogo *e, Paciencia *p, int idx_orig, int idx_dest, int n) {
    if (validacoesBasicas(e, idx_orig, idx_dest, n) == 0) return 0;

    Pilha *orig = &e->pilhas[idx_orig];
    Pilha *dest = &e->pilhas[idx_dest];
    Carta seq[MAX_CARTAS_PILHA];
    construirSequencia(seq, orig, n);

    int valida = 0;
    for (int i = 0; i < p->num_movimentos && valida == 0; i++) {
        RegraMovimento *r = &p->movimentos[i];
        if (strcmp(r->tipo_origem, orig->tipo) == 0 &&
            strcmp(r->tipo_destino, dest->tipo) == 0 &&
            regraPermite(r, dest, seq, n) == 1) {
            valida = 1;
        }
    }
    return valida;
}

/* ==================================================================
 * MOVER CARTAS
 * ================================================================== */

int moverCartasEntrePilhas(EstadoJogo *e, int idx_orig, int idx_dest, int n) {
    Pilha *orig = &e->pilhas[idx_orig];
    Pilha *dest = &e->pilhas[idx_dest];
    int inicio = orig->num_cartas - n;
    for (int i = 0; i < n; i++) {
        dest->cartas[dest->num_cartas++] = orig->cartas[inicio + i];
        orig->num_cartas--;
    }
    aplicarVisibilidadePilha(orig);
    aplicarVisibilidadePilha(dest);
    return 1;
}

/* ==================================================================
 * AUTO MOVIMENTOS
 * Procuram aplicar repetidamente as regras AUTO até não haver mais
 * nada para fazer. Decompostos em micro-funções para respeitar os
 * limites de complexidade.
 * ================================================================== */

/* Tenta mover n cartas entre duas pilhas concretas usando uma regra. */
static int tentarAutoComCartas(EstadoJogo *e, Paciencia *p,
                               int o, int d, int n) {
    if (jogadaValida(e, p, o, d, n) == 1) {
        moverCartasEntrePilhas(e, o, d, n);
        return 1;
    }
    return 0;
}

/* Tenta aplicar uma regra entre duas pilhas, percorrendo todos os
 * possíveis tamanhos de sequência. */
static int tentarRegraEntreDuas(EstadoJogo *e, Paciencia *p,
                                int o, int d, RegraMovimento *r) {
    if (strcmp(e->pilhas[o].tipo, r->tipo_origem) != 0) return 0;
    if (strcmp(e->pilhas[d].tipo, r->tipo_destino) != 0) return 0;
    int max_n = (r->permite_sequencia == 1) ? e->pilhas[o].num_cartas : 1;
    int feito = 0;
    for (int n = 1; n <= max_n && feito == 0; n++) {
        if (tentarAutoComCartas(e, p, o, d, n) == 1) feito = 1;
    }
    return feito;
}

/* Faz uma passagem por todas as combinações origem/destino para uma
 * só regra automovimento. */
static int aplicarUmaRegraAuto(EstadoJogo *e, Paciencia *p, RegraMovimento *r) {
    int feito = 0;
    for (int o = 0; o < e->num_pilhas && feito == 0; o++) {
        for (int d = 0; d < e->num_pilhas && feito == 0; d++) {
            if (tentarRegraEntreDuas(e, p, o, d, r) == 1) feito = 1;
        }
    }
    return feito;
}

/* Faz uma passagem por todas as regras AUTO. */
static int correrTodasRegrasAuto(EstadoJogo *e, Paciencia *p) {
    int feito = 0;
    for (int i = 0; i < p->num_auto && feito == 0; i++) {
        if (aplicarUmaRegraAuto(e, p, &p->auto_movimentos[i]) == 1) feito = 1;
    }
    return feito;
}

int aplicarAutoMovimentos(EstadoJogo *e, Paciencia *p) {
    int moveu_algum = 0;
    int moveu_agora = 1;
    while (moveu_agora == 1) {
        moveu_agora = correrTodasRegrasAuto(e, p);
        if (moveu_agora == 1) moveu_algum = 1;
    }
    return moveu_algum;
}

/* ==================================================================
 * VITÓRIA
 * ================================================================== */

int verificarVitoriaEstado(EstadoJogo *e, Paciencia *p) {
    int vitoria = 1;
    for (int i = 0; i < p->num_vitorias && vitoria == 1; i++) {
        int total = numCartasTipo(e, p->vitorias[i].tipo_pilha);
        if (total != p->vitorias[i].num_cartas) vitoria = 0;
    }
    return vitoria;
}
