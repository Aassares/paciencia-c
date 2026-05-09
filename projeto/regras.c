#include "regras.h"
#include "carta.h"

/* ------------------------------------------------------------------
 * Implementação do módulo regras. Cada validação está partida em
 * micro-funções de modo a ficarem todas abaixo de complexidade 10
 * e 15 statements.
 * ------------------------------------------------------------------ */

/* Devolve 1 se as duas cartas têm o mesmo naipe. */
static int mesmoNaipe(Carta c1, Carta c2) {
    return naipeCarta(c1) == naipeCarta(c2);
}

/* Devolve 1 se as duas cartas têm a mesma cor.
 * Convenção: OUROS e COPAS são vermelhos (cor 0); ESPADAS e PAUS são
 * pretos (cor 1). */
static int corCarta(Carta c) {
    int n = naipeCarta(c);
    return (n == OUROS || n == COPAS) ? 0 : 1;
}

static int mesmaCor(Carta c1, Carta c2) {
    return corCarta(c1) == corCarta(c2);
}

/* Verifica a ordem de valores entre duas cartas consecutivas da
 * sequência conforme a flag '[' ou ']'. 1 se ok, 0 se viola. */
static int validarOrdemPar(Carta a, Carta b, RegraMovimento *r) {
    int ok = 1;
    if (r->ordem == -1 && valorCarta(a) != valorCarta(b) + 1) ok = 0;
    if (r->ordem ==  1 && valorCarta(a) != valorCarta(b) - 1) ok = 0;
    return ok;
}

/* Verifica naipe/cor entre duas cartas consecutivas da sequência. */
static int validarNaipeCorPar(Carta a, Carta b, RegraMovimento *r) {
    int ok = 1;
    if (r->naipe == 'm' && !mesmoNaipe(a, b)) ok = 0;
    if (r->naipe == 'x' &&  mesmoNaipe(a, b)) ok = 0;
    if (r->cor   == 'c' && !mesmaCor(a, b))   ok = 0;
    if (r->cor   == 'd' &&  mesmaCor(a, b))   ok = 0;
    return ok;
}

/* Itera os pares (i, i+1) da sequência aplicando os testes acima. */
int validarSequencia(Carta *seq, int n, RegraMovimento *r) {
    if (n <= 1) return 1;
    int valido = 1;
    for (int i = 0; i < n - 1 && valido == 1; i++) {
        if (validarOrdemPar(seq[i], seq[i+1], r) == 0) valido = 0;
        if (validarNaipeCorPar(seq[i], seq[i+1], r) == 0) valido = 0;
    }
    return valido;
}

/* Verifica a relação de valor entre o topo da sequência e o topo
 * do destino. */
static int validarValorDestino(Carta t_seq, Carta t_dest, RegraMovimento *r) {
    int ok = 1;
    if (r->valor == -1 && valorCarta(t_seq) != valorCarta(t_dest) - 1) ok = 0;
    if (r->valor ==  1 && valorCarta(t_seq) != valorCarta(t_dest) + 1) ok = 0;
    if (r->valor ==  2) {
        int dif = valorCarta(t_seq) - valorCarta(t_dest);
        if (dif != 1 && dif != -1) ok = 0;
    }
    return ok;
}

/* Verifica naipe/cor entre o topo da sequência e o topo do destino. */
static int validarNaipeCorDestino(Carta t_seq, Carta t_dest, RegraMovimento *r) {
    int ok = 1;
    if (r->naipe == 'M' && !mesmoNaipe(t_seq, t_dest)) ok = 0;
    if (r->naipe == 'X' &&  mesmoNaipe(t_seq, t_dest)) ok = 0;
    if (r->cor   == 'C' && !mesmaCor(t_seq, t_dest))   ok = 0;
    if (r->cor   == 'D' &&  mesmaCor(t_seq, t_dest))   ok = 0;
    return ok;
}

/* Função principal: combina destino_vazio + valor + naipe/cor. */
int validarRelacaoDestino(Carta t_seq, Carta t_dest, RegraMovimento *r, int dest_vazio) {
    if (r->destino_vazio == 1 && dest_vazio == 0) return 0;
    if (dest_vazio == 1) return 1;
    if (validarValorDestino(t_seq, t_dest, r) == 0) return 0;
    if (validarNaipeCorDestino(t_seq, t_dest, r) == 0) return 0;
    return 1;
}

/* Verifica a presença de Ás ou Rei nas posições exigidas pelas
 * flags 'a','A','k','K'. seq[0] é o topo; seq[n-1] é o fundo. */
int validarCartaEspecial(Carta *seq, int n, RegraMovimento *r) {
    int ok = 1;
    if (r->carta_as  == 'a' && valorCarta(seq[0])   != AS)  ok = 0;
    if (r->carta_as  == 'A' && valorCarta(seq[n-1]) != AS)  ok = 0;
    if (r->carta_rei == 'k' && valorCarta(seq[0])   != REI) ok = 0;
    if (r->carta_rei == 'K' && valorCarta(seq[n-1]) != REI) ok = 0;
    return ok;
}
