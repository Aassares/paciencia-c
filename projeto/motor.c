#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "motor.h"
#include "dsl.h"
#include "pilha.h"
#include "baralho.h"
#include "undo.h"
#include "saveload.h"
#include "interface.h"

/* ==================================================================
 * IMPRESSÃO DO TABULEIRO UNIVERSAL
 * Vertical: cabeçalho com tipos e índices, depois as cartas linha
 * a linha como num jogo "real".
 * ================================================================== */

/* Imprime cabeçalhos: nome do tipo de cada pilha e respectivo índice. */
static void imprimirCabecalhos(EstadoJogo *e) {
    printf("\n");
    for (int i = 0; i < e->num_pilhas; i++) printf(" %-5s ", e->pilhas[i].tipo);
    printf("\n");
    for (int i = 0; i < e->num_pilhas; i++) printf(" [%02d]  ", i);
    printf("\n");
}

/* Imprime uma linha horizontal: a l-ésima carta de cada pilha. */
static void imprimirLinhaUniversal(EstadoJogo *e, int linha) {
    for (int c = 0; c < e->num_pilhas; c++) {
        if (linha < e->pilhas[c].num_cartas) {
            mostrarCarta(e->pilhas[c].cartas[linha]);
            printf(" ");
        } else {
            printf("       ");
        }
    }
    printf("\n");
}

/* Encontra a coluna mais alta (para saber até onde imprimir). */
static int alturaMaxEstado(EstadoJogo *e) {
    int max_h = 0;
    for (int i = 0; i < e->num_pilhas; i++) {
        if (e->pilhas[i].num_cartas > max_h) max_h = e->pilhas[i].num_cartas;
    }
    return max_h;
}

static void imprimirTabuleiroUniversal(EstadoJogo *e) {
    int max_h = alturaMaxEstado(e);
    imprimirCabecalhos(e);
    printf("----------------------------------------------------------------------\n");
    for (int l = 0; l < max_h; l++) {
        imprimirLinhaUniversal(e, l);
    }
    printf("----------------------------------------------------------------------\n");
}

/* ==================================================================
 * LISTAGEM E ESCOLHA DE PACIÊNCIAS DA PASTA paciencias/
 * ================================================================== */

#define MAX_PACIENCIAS 32
#define NOME_MAX       128

/* Devolve 1 se a string termina em ".paciencia". */
static int terminaPaciencia(const char *nome) {
    int n = (int) strlen(nome);
    int s = (int) strlen(".paciencia");
    if (n < s) return 0;
    return strcmp(nome + n - s, ".paciencia") == 0;
}

/* Lê os nomes dos ficheiros .paciencia na pasta "paciencias/". */
static int listarPaciencias(char nomes[][NOME_MAX], int max) {
    DIR *d = opendir("paciencias");
    if (d == NULL) {
        printf("ERRO: pasta 'paciencias' nao encontrada.\n");
        return 0;
    }
    int n = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL && n < max) {
        if (terminaPaciencia(ent->d_name) == 1) {
            strncpy(nomes[n], ent->d_name, NOME_MAX - 1);
            nomes[n][NOME_MAX - 1] = '\0';
            n++;
        }
    }
    closedir(d);
    return n;
}

/* Mostra o menu numerado e lê a escolha. Devolve o índice escolhido
 * ou -1 se o utilizador quiser sair. */
static int escolherPaciencia(char nomes[][NOME_MAX], int n) {
    printf("\n=== Paciencias disponiveis ===\n");
    for (int i = 0; i < n; i++) {
        printf("  %d. %s\n", i + 1, nomes[i]);
    }
    printf("  0. Voltar\n");
    printf("Escolha: ");
    int op = 0;
    if (scanf("%d", &op) != 1) return -1;
    if (op <= 0 || op > n) return -1;
    return op - 1;
}

/* ==================================================================
 * INICIALIZAÇÃO DO JOGO ESCOLHIDO
 * ================================================================== */

/* Constrói o caminho completo "paciencias/<nome>". */
static void construirCaminho(char *destino, int tam, const char *nome) {
    snprintf(destino, tam, "paciencias/%s", nome);
}

/* Cria o baralho conforme o número de baralhos pedidos pela paciência,
 * embaralha e devolve. */
static void prepararBaralho(Baralho *b, Paciencia *p) {
    criarBaralhoMultiplo(b, p->num_baralhos);
    baralhar(b);
}

/* ==================================================================
 * CICLO PRINCIPAL DO MOTOR (m, u, s, l, q)
 * ================================================================== */

/* Pede ao utilizador origem/destino/qtd e tenta executar uma jogada. */
static void realizarMovimento(EstadoJogo *e, Paciencia *p, Historico *h) {
    int orig, dest, n;
    printf("Origem (ID), Destino (ID) e Qtd: ");
    if (scanf("%d %d %d", &orig, &dest, &n) != 3) {
        printf("Entrada invalida.\n");
        return;
    }
    if (jogadaValida(e, p, orig, dest, n) == 0) {
        printf("ERRO: jogada invalida.\n");
        return;
    }
    guardarEstado(h, e);
    moverCartasEntrePilhas(e, orig, dest, n);
    aplicarAutoMovimentos(e, p);
    printf("Movimento realizado.\n");
}

/* Trata a opção 's': gravar jogo. */
static void tratarSave(EstadoJogo *e, Paciencia *p) {
    salvarJogo("save.txt", p, e->pilhas, e->num_pilhas);
}

/* Trata a opção 'l': informa o utilizador. O load efectivo é feito
 * fora do ciclo (no menu inicial), porque pode mudar a paciência. */
static void tratarLoad(void) {
    printf("Para carregar um jogo, saia (q) e use a opcao 'L' no menu inicial.\n");
}

/* Encaminhador de comandos. */
static void processarComando(char cmd, EstadoJogo *e, Paciencia *p,
                             Historico *h) {
    if      (cmd == 'm') realizarMovimento(e, p, h);
    else if (cmd == 'u') {
        if (restaurarEstado(h, e) == 0) printf("Sem mais undos.\n");
    }
    else if (cmd == 's') tratarSave(e, p);
    else if (cmd == 'l') tratarLoad();
    else if (cmd != 'q') printf("Comando desconhecido.\n");
}

/* Executa um turno do motor universal. Devolve o comando lido. */
static char turnoMotor(EstadoJogo *e, Paciencia *p, Historico *h) {
    char cmd = ' ';
    imprimirTabuleiroUniversal(e);
    printf("\n(m)over  (u)ndo  (s)ave  (l)oad  (q)uit: ");
    if (scanf(" %c", &cmd) == 1) {
        processarComando(cmd, e, p, h);
    } else {
        cmd = 'q';
    }
    return cmd;
}

static void cicloPrincipalJogo(EstadoJogo *e, Paciencia *p, Historico *h) {
    char cmd = ' ';
    while (cmd != 'q' && verificarVitoriaEstado(e, p) == 0) {
        cmd = turnoMotor(e, p, h);
    }
    if (verificarVitoriaEstado(e, p) == 1) {
        printf("\nParabens! Venceste a paciencia '%s'!\n", p->nome);
    }
}

/* ==================================================================
 * INICIAR UM JOGO (ESCOLHA NORMAL OU LOAD)
 * ================================================================== */

/* Cria estado, inicializa histórico e corre o ciclo principal.
 * Historico é alocado no heap por ser uma estrutura grande. */
static void executarSessao(Paciencia *p) {
    Baralho b;
    prepararBaralho(&b, p);
    EstadoJogo *e = criarEstadoJogo(p, &b);
    Historico *h = calloc(1, sizeof(Historico));
    if (e != NULL && h != NULL) {
        inicializarHistorico(h);
        cicloPrincipalJogo(e, p, h);
    }
    if (e != NULL) liberarEstadoJogo(e);
    if (h != NULL) free(h);
}

/* Inicia um jogo a partir de um ficheiro .paciencia (sem load). */
static void jogarPaciencia(const char *nome_ficheiro) {
    char caminho[NOME_MAX + 16];
    construirCaminho(caminho, sizeof(caminho), nome_ficheiro);
    Paciencia *p = lerPaciencia(caminho);
    if (p == NULL) {
        printf("ERRO: nao foi possivel abrir '%s'.\n", caminho);
        return;
    }
    printf("\nA jogar: %s\n", p->nome);
    executarSessao(p);
    liberarPaciencia(p);
}

/* Lê apenas a 1.ª linha do save para descobrir que paciência usar. */
static int lerNomePaciencaDoSave(const char *path_save, char *out, int max) {
    FILE *f = fopen(path_save, "r");
    if (f == NULL) {
        printf("save.txt nao encontrado.\n");
        return 0;
    }
    int ok = (fgets(out, max, f) != NULL) ? 1 : 0;
    fclose(f);
    if (ok == 1) out[strcspn(out, "\r\n")] = '\0';
    return ok;
}

/* Executa uma sessão a partir de um EstadoJogo já carregado. */
static void executarSessaoComEstado(Paciencia *p, EstadoJogo *e) {
    Historico *h = calloc(1, sizeof(Historico));
    if (h != NULL) {
        inicializarHistorico(h);
        cicloPrincipalJogo(e, p, h);
        free(h);
    }
    liberarEstadoJogo(e);
}

/* Carrega um jogo gravado a partir de "save.txt". */
static void carregarEJogar(void) {
    char nome[NOME_MAX] = "";
    if (lerNomePaciencaDoSave("save.txt", nome, NOME_MAX) == 0) return;
    char caminho[NOME_MAX + 16];
    construirCaminho(caminho, sizeof(caminho), nome);
    Paciencia *p = lerPaciencia(caminho);
    if (p == NULL) {
        printf("ERRO: paciencia '%s' nao encontrada.\n", nome);
        return;
    }
    char nome_lido[NOME_MAX];
    EstadoJogo *e = carregarJogo("save.txt", p, nome_lido, NOME_MAX);
    if (e != NULL) {
        printf("Jogo carregado.\n");
        executarSessaoComEstado(p, e);
    }
    liberarPaciencia(p);
}

/* ==================================================================
 * MENU PRINCIPAL DO MOTOR
 * ================================================================== */

/* Trata a opção 'J' (jogar uma paciência). */
static void opcaoJogar(char nomes[][NOME_MAX], int n) {
    int idx = escolherPaciencia(nomes, n);
    if (idx >= 0) jogarPaciencia(nomes[idx]);
}

/* Mostra menu, recebe escolha e dispara acção. Devolve 0 quando
 * pretender sair. */
static int menuMotor(char nomes[][NOME_MAX], int n) {
    printf("\n--- Motor Universal ---\n");
    printf("  J. Jogar uma paciencia\n");
    printf("  L. Carregar jogo gravado (save.txt)\n");
    printf("  Q. Voltar ao menu principal\n");
    printf("Opcao: ");
    char op = ' ';
    if (scanf(" %c", &op) != 1) return 0;
    if (op == 'J' || op == 'j') { opcaoJogar(nomes, n); return 1; }
    if (op == 'L' || op == 'l') { carregarEJogar();      return 1; }
    return 0;
}

void iniciarMotorUniversal(void) {
    char nomes[MAX_PACIENCIAS][NOME_MAX];
    int n = listarPaciencias(nomes, MAX_PACIENCIAS);
    if (n == 0) {
        printf("Nao foram encontradas paciencias para jogar.\n");
        return;
    }
    int continuar = 1;
    while (continuar == 1) {
        continuar = menuMotor(nomes, n);
    }
}
