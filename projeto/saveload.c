#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saveload.h"

/* ==================================================================
 * SERIALIZAÇÃO DE CARTAS (carta -> string e string -> carta)
 * ================================================================== */

/* Devolve o caractere do naipe no formato do save. */
static char naipeParaChar(Naipe n) {
    char c = '?';
    if      (n == PAUS)    c = 'C';
    else if (n == OUROS)   c = 'D';
    else if (n == COPAS)   c = 'H';
    else if (n == ESPADAS) c = 'S';
    return c;
}

/* Converte um carácter de naipe lido do save num enum Naipe.
 * Devolve -1 se desconhecido. */
static int charParaNaipe(char c) {
    int r = -1;
    if      (c == 'C') r = PAUS;
    else if (c == 'D') r = OUROS;
    else if (c == 'H') r = COPAS;
    else if (c == 'S') r = ESPADAS;
    return r;
}

/* Escreve o valor da carta no buffer. */
static void valorParaTexto(int valor, char buf[3]) {
    if      (valor == AS)     strcpy(buf, "A");
    else if (valor == VALETE) strcpy(buf, "J");
    else if (valor == DAMA)   strcpy(buf, "Q");
    else if (valor == REI)    strcpy(buf, "K");
    else                      sprintf(buf, "%d", valor);
}

/* Converte um token de valor (1 ou 2 chars) num enum Valor.
 * Devolve -1 se inválido. */
static int textoParaValor(const char *txt) {
    int v = -1;
    if      (strcmp(txt, "A")  == 0) v = AS;
    else if (strcmp(txt, "J")  == 0) v = VALETE;
    else if (strcmp(txt, "Q")  == 0) v = DAMA;
    else if (strcmp(txt, "K")  == 0) v = REI;
    else {
        int n = atoi(txt);
        if (n >= 2 && n <= 10) v = n;
    }
    return v;
}

/* Escreve uma carta no formato "<valor><naipe>" seguido de espaço. */
static void escreverCartaFormato(FILE *f, Carta c) {
    char val[3];
    valorParaTexto(c.valor, val);
    char naipe = naipeParaChar(c.naipe);
    fprintf(f, "%s%c ", val, naipe);
}

/* Lê uma carta a partir de um token tipo "10H" / "AS" / "QD".
 * Devolve 1 se leu com sucesso, 0 caso contrário. */
static int parseCarta(const char *token, Carta *out) {
    int len = (int) strlen(token);
    if (len < 2) return 0;
    char valTxt[3] = {0};
    strncpy(valTxt, token, len - 1);
    int v = textoParaValor(valTxt);
    int n = charParaNaipe(token[len - 1]);
    if (v < 0 || n < 0) return 0;
    *out = criarCarta((Valor) v, (Naipe) n);
    return 1;
}

/* ==================================================================
 * SALVAR JOGO
 * ================================================================== */

void salvarJogo(const char* filename, Paciencia* p,
                Pilha pilhas[], int num) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERRO: nao foi possivel criar o ficheiro de save.\n");
        return;
    }
    fprintf(f, "%s.paciencia\n", p->nome);
    for (int i = 0; i < num; i++) {
        for (int j = 0; j < pilhas[i].num_cartas; j++) {
            escreverCartaFormato(f, pilhas[i].cartas[j]);
        }
        fprintf(f, "\n");
    }
    fclose(f);
    printf("Jogo gravado em '%s'.\n", filename);
}

/* ==================================================================
 * CARREGAR JOGO
 * ================================================================== */

/* Tira o '\n' final da linha, se existir. */
static void chomp(char *s) {
    int len = (int) strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r')) {
        s[--len] = '\0';
    }
}

/* Configura uma pilha vazia a partir do nome do tipo. Usa o mesmo
 * algoritmo do criarEstadoJogo, mas evita duplicação por estar isolado. */
static void configurarPilhaParaLoad(Pilha *pl, Paciencia *p, const char *tipo) {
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

/* Lê uma linha do ficheiro de save e enche a pilha pl com as cartas
 * que aparecem nessa linha (separadas por espaços). */
static void preencherPilhaDeLinha(Pilha *pl, char *linha) {
    char *token = strtok(linha, " \t\n\r");
    while (token != NULL) {
        Carta c;
        if (parseCarta(token, &c) == 1) {
            pl->cartas[pl->num_cartas++] = c;
        }
        token = strtok(NULL, " \t\n\r");
    }
    aplicarVisibilidadePilha(pl);
}

/* Lê a primeira linha do save e copia o nome da paciência. Devolve 1
 * se conseguiu, 0 caso contrário. */
static int lerNomePaciencia(FILE *f, char *nome_paciencia, int buf) {
    char linha[1024];
    if (fgets(linha, sizeof(linha), f) == NULL) return 0;
    chomp(linha);
    strncpy(nome_paciencia, linha, buf - 1);
    nome_paciencia[buf - 1] = '\0';
    return 1;
}

/* Lê e preenche as pilhas do estado a partir das linhas restantes. */
static void lerPilhasDoSave(FILE *f, EstadoJogo *e, Paciencia *p) {
    char linha[1024];
    e->num_pilhas = p->num_inits;
    for (int i = 0; i < p->num_inits; i++) {
        configurarPilhaParaLoad(&e->pilhas[i], p, p->inits[i].tipo_pilha);
        if (fgets(linha, sizeof(linha), f) != NULL) {
            preencherPilhaDeLinha(&e->pilhas[i], linha);
        }
    }
}

EstadoJogo* carregarJogo(const char* filename, Paciencia *p,
                         char *nome_paciencia, int tamanho_buffer) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("ERRO: ficheiro de save nao encontrado.\n");
        return NULL;
    }
    EstadoJogo *e = NULL;
    if (lerNomePaciencia(f, nome_paciencia, tamanho_buffer) == 1) {
        e = calloc(1, sizeof(EstadoJogo));
        if (e != NULL) lerPilhasDoSave(f, e, p);
    }
    fclose(f);
    return e;
}
