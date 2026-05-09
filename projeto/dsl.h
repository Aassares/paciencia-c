#ifndef DSL_H
#define DSL_H

#include "regras.h"

/* ------------------------------------------------------------------
 * Módulo: dsl
 * Representa em memória uma Paciência descrita num ficheiro .paciencia
 * (DSL definida no enunciado). O parser lê o ficheiro linha a linha e
 * preenche as estruturas abaixo.
 * ------------------------------------------------------------------ */

/* Comando DSL: TIPO <nome> <flags> */
typedef struct {
    char nome[20];          /* Ex: "TAB", "FUND", "STOCK"          */
    int visibilidade;       /* '=' = 2 (todas), '_' = 0, '^' = 1   */
    int max_cartas;         /* '1' = 1; -1 = sem limite            */
} TipoPilha;

/* Comando DSL: INIT <tipo> <n> */
typedef struct {
    char tipo_pilha[20];
    int num_cartas;
} InitInstrucao;

/* Comando DSL: WIN <tipo> <n> */
typedef struct {
    char tipo_pilha[20];
    int num_cartas;
} CondicaoVitoria;

/* Representa a paciência completa lida do ficheiro. */
typedef struct {
    char nome[50];                        /* JOGO <nome>                   */
    int  num_baralhos;                    /* BARALHOS <n>                  */

    TipoPilha       tipos[10];            /* TIPO ...                      */
    int             num_tipos;

    InitInstrucao   inits[50];            /* INIT ...                      */
    int             num_inits;

    RegraMovimento  movimentos[50];       /* MOV ...                       */
    int             num_movimentos;

    RegraMovimento  auto_movimentos[20];  /* AUTO ...                      */
    int             num_auto;

    CondicaoVitoria vitorias[10];         /* WIN ...                       */
    int             num_vitorias;
} Paciencia;

/* Lê e devolve uma paciência. Devolve NULL em caso de erro. O chamador
 * é responsável por libertar com liberarPaciencia. */
Paciencia* lerPaciencia(const char* filename);

/* Liberta a memória ocupada por uma paciência. */
void liberarPaciencia(Paciencia* p);

/* Processa as flags de uma regra MOV ou AUTO. Exposto porque o motor
 * o usa indirectamente através do parser. */
void processarFlagsMovimento(RegraMovimento* r, const char* orig,
                             const char* dest, const char* flags);

#endif
