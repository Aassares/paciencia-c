#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dsl.h"

/* ==================================================================
 * MICRO-FUNÇÕES PARA PROCESSAR FLAGS DAS REGRAS MOV / AUTO
 * Cada uma trata um subconjunto de flags. Decompostas para respeitar
 * os limites de complexidade ciclomática e statements.
 * ================================================================== */

/* Trata as flags relacionadas com a estrutura da sequência e o
 * valor relativo: '+', '[', ']', '<', '>', '~'. */
static void lerFlagEstruturaValor(RegraMovimento* r, char f) {
    if      (f == '+') r->permite_sequencia = 1;
    else if (f == '[') r->ordem = -1;
    else if (f == ']') r->ordem = 1;
    else if (f == '<') r->valor = -1;
    else if (f == '>') r->valor = 1;
    else if (f == '~') r->valor = 2;
}

/* Trata as flags de naipe e cor: 'm','M','x','X','c','C','d','D'. */
static void lerFlagNaipeCor(RegraMovimento* r, char f) {
    if      (f == 'm' || f == 'M' || f == 'x' || f == 'X') r->naipe = f;
    else if (f == 'c' || f == 'C' || f == 'd' || f == 'D') r->cor   = f;
}

/* Trata as restantes flags especiais: 'V','a','A','k','K','*'. */
static void lerFlagEspecial(RegraMovimento* r, char f) {
    if      (f == 'V') r->destino_vazio = 1;
    else if (f == 'a' || f == 'A') r->carta_as  = f;
    else if (f == 'k' || f == 'K') r->carta_rei = f;
    else if (f == '*') r->sem_restricoes = 1;
}

/* Preenche uma RegraMovimento a partir da origem, destino e flags
 * lidas em texto. */
void processarFlagsMovimento(RegraMovimento* r, const char* orig,
                             const char* dest, const char* flags) {
    strcpy(r->tipo_origem, orig);
    strcpy(r->tipo_destino, dest);
    for (int i = 0; flags[i] != '\0'; i++) {
        lerFlagEstruturaValor(r, flags[i]);
        lerFlagNaipeCor(r, flags[i]);
        lerFlagEspecial(r, flags[i]);
    }
}

/* ==================================================================
 * MICRO-FUNÇÕES PARA LER CADA COMANDO DA DSL
 * ================================================================== */

/* Processa JOGO e BARALHOS. */
static void lerComandoSimples(Paciencia* p, const char* cmd, const char* linha) {
    if (strcmp(cmd, "JOGO") == 0) {
        sscanf(linha, "JOGO %49s", p->nome);
    } else if (strcmp(cmd, "BARALHOS") == 0) {
        sscanf(linha, "BARALHOS %d", &p->num_baralhos);
    }
}

/* Aplica uma única flag de visibilidade ou de tamanho a um TipoPilha. */
static void analisarFlagTipo(TipoPilha* t, char f) {
    if      (f == '=') t->visibilidade = 2;
    else if (f == '_') t->visibilidade = 0;
    else if (f == '^') t->visibilidade = 1;
    else if (f == '1') t->max_cartas = 1;
}

/* Processa o comando TIPO. */
static void lerComandoTipo(Paciencia* p, const char* linha) {
    char nome[20];
    char flags[20] = "";
    if (sscanf(linha, "TIPO %19s %19s", nome, flags) >= 1) {
        TipoPilha* t = &p->tipos[p->num_tipos];
        strcpy(t->nome, nome);
        t->max_cartas = -1;
        t->visibilidade = 2;
        for (int i = 0; flags[i] != '\0'; i++) {
            analisarFlagTipo(t, flags[i]);
        }
        p->num_tipos++;
    }
}

/* Processa INIT e WIN, que partilham a forma "<tipo> <n>". */
static void lerComandoInitWin(Paciencia* p, const char* cmd, const char* linha) {
    char nome[20];
    int n;
    if (strcmp(cmd, "INIT") == 0 && sscanf(linha, "INIT %19s %d", nome, &n) == 2) {
        strcpy(p->inits[p->num_inits].tipo_pilha, nome);
        p->inits[p->num_inits].num_cartas = n;
        p->num_inits++;
    } else if (strcmp(cmd, "WIN") == 0 && sscanf(linha, "WIN %19s %d", nome, &n) == 2) {
        strcpy(p->vitorias[p->num_vitorias].tipo_pilha, nome);
        p->vitorias[p->num_vitorias].num_cartas = n;
        p->num_vitorias++;
    }
}

/* Processa MOV e AUTO. */
static void lerComandoMovAuto(Paciencia* p, const char* cmd, const char* linha) {
    char orig[20];
    char dest[20];
    char flags[50] = "";
    if (strcmp(cmd, "MOV") == 0 &&
        sscanf(linha, "MOV %19s %19s %49s", orig, dest, flags) >= 2) {
        processarFlagsMovimento(&p->movimentos[p->num_movimentos], orig, dest, flags);
        p->num_movimentos++;
    } else if (strcmp(cmd, "AUTO") == 0 &&
               sscanf(linha, "AUTO %19s %19s %49s", orig, dest, flags) >= 2) {
        processarFlagsMovimento(&p->auto_movimentos[p->num_auto], orig, dest, flags);
        p->num_auto++;
    }
}

/* Encaminhador: dado o comando, dispara a micro-função correspondente. */
static void processarLinha(Paciencia* p, const char* cmd, const char* linha) {
    if (strcmp(cmd, "JOGO") == 0 || strcmp(cmd, "BARALHOS") == 0) {
        lerComandoSimples(p, cmd, linha);
    } else if (strcmp(cmd, "TIPO") == 0) {
        lerComandoTipo(p, linha);
    } else if (strcmp(cmd, "INIT") == 0 || strcmp(cmd, "WIN") == 0) {
        lerComandoInitWin(p, cmd, linha);
    } else if (strcmp(cmd, "MOV") == 0 || strcmp(cmd, "AUTO") == 0) {
        lerComandoMovAuto(p, cmd, linha);
    }
}

/* ==================================================================
 * LIMPEZA DE LINHAS
 * O enunciado diz que tudo após '#' deve ser ignorado e que linhas
 * em branco são ignoradas.
 * ================================================================== */

/* Trunca a linha no primeiro '#' encontrado (comentário inline). */
static void removerComentario(char* linha) {
    char* p = strchr(linha, '#');
    if (p != NULL) {
        *p = '\0';
    }
}

/* Verifica se a linha (já sem comentário) tem algum carácter útil. */
static int linhaTemConteudo(const char* linha) {
    int tem = 0;
    for (int i = 0; linha[i] != '\0' && tem == 0; i++) {
        char c = linha[i];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            tem = 1;
        }
    }
    return tem;
}

/* Lê o ficheiro inteiro, linha a linha. */
static void processarFicheiro(FILE *file, Paciencia *p) {
    char linha[256];
    char cmd[50];
    while (fgets(linha, sizeof(linha), file) != NULL) {
        removerComentario(linha);
        if (linhaTemConteudo(linha) == 1) {
            if (sscanf(linha, "%49s", cmd) == 1) {
                processarLinha(p, cmd, linha);
            }
        }
    }
}

/* ==================================================================
 * API PÚBLICA
 * ================================================================== */

Paciencia* lerPaciencia(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) return NULL;
    Paciencia *p = calloc(1, sizeof(Paciencia));
    if (p != NULL) {
        p->num_baralhos = 1; /* default razoável se BARALHOS for omitido */
        processarFicheiro(file, p);
    }
    fclose(file);
    return p;
}

void liberarPaciencia(Paciencia* p) {
    if (p != NULL) free(p);
}
