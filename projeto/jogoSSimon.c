#include <stdio.h>
#include <locale.h>
#include "jogoSSimon.h"
#include "interface.h"

/* ==================================================================
 * AUXILIARES
 * ================================================================== */

/* Devolve 1 se c2 está exactamente um valor acima de c1. */
int compararCartasSS(Carta c1, Carta c2) {
    return (c1.valor == c2.valor - 1) ? 1 : 0;
}

/* Verifica se cartas[0..num-1] formam uma sequência decrescente,
 * todas do mesmo naipe. Para num <= 1 é trivialmente verdade. */
int sequenciaDescendenteMesmoNaipe(Carta* cartas, int num) {
    if (num <= 1) return 1;
    int ok = 1;
    for (int i = 0; i < num - 1 && ok == 1; i++) {
        if (valorCarta(cartas[i]) != valorCarta(cartas[i+1]) + 1) ok = 0;
        if (naipeCarta(cartas[i]) != naipeCarta(cartas[i+1]))     ok = 0;
    }
    return ok;
}

int contaCartasColuna(Carta matriz[SCOLUNAS][52], int coluna) {
    int total = 0;
    for (int i = 0; i < 52; i++) {
        if (matriz[coluna][i].visivel != 0) total++;
    }
    return total;
}

Carta* obterCartaTopo(Carta matriz[SCOLUNAS][52], int coluna) {
    int n = contaCartasColuna(matriz, coluna);
    if (n > 0) return &matriz[coluna][n-1];
    return NULL;
}

/* ==================================================================
 * INICIALIZAÇÃO
 * ================================================================== */

void tabuleiroInvisivel(Carta matriz[SCOLUNAS][52]) {
    for (int c = 0; c < SCOLUNAS; c++) {
        for (int i = 0; i < 52; i++) {
            matriz[c][i].visivel = 0;
        }
    }
}

/* Distribuição clássica do Simple Simon: 8,8,8,7,6,5,4,3,2,1. */
void tabuleiro(Baralho *b, Carta matriz[SCOLUNAS][52]) {
    int cartasPorColuna[SCOLUNAS] = {8, 8, 8, 7, 6, 5, 4, 3, 2, 1};
    tabuleiroInvisivel(matriz);
    for (int c = 0; c < SCOLUNAS; c++) {
        for (int i = 0; i < cartasPorColuna[c]; i++) {
            matriz[c][i] = b->cartas[--b->topo];
            virarCarta(&matriz[c][i]);
        }
    }
}

void inicializarFundacao(Carta c, Carta fundacoes[4]) {
    for (int i = 0; i < 4; i++) {
        fundacoes[i] = c;
    }
}

/* Carta sentinela usada para representar slots vazios. */
static Carta cartaVazia(void) {
    Carta c;
    c.visivel = 0;
    c.naipe = PAUS;   /* qualquer naipe; o que importa é visivel = 0 */
    c.valor = 0;
    return c;
}

void inicializarJogoSSimon(Baralho *b, Carta matriz[SCOLUNAS][52],
                           Carta fundacoes[4]) {
    Carta c = cartaVazia();
    for (int n = 0; n < SCOLUNAS; n++) {
        for (int l = 0; l < 52; l++) {
            matriz[n][l] = c;
        }
    }
    criarBaralho(b);
    baralhar(b);
    tabuleiro(b, matriz);
    inicializarFundacao(c, fundacoes);
}

/* ==================================================================
 * VALIDAÇÃO E MOVIMENTO
 * ================================================================== */

/* Tenta encontrar a partir de que índice da coluna origem se forma
 * uma sequência válida que pode ir parar à coluna destino.
 * Devolve quantas cartas seriam movidas, 0 se não há jogada. */
int verificarJogadaValida(Carta matriz[SCOLUNAS][52], int origem, int destino) {
    if (origem == destino) return 0;
    int qO = contaCartasColuna(matriz, origem);
    int qD = contaCartasColuna(matriz, destino);
    if (qO == 0) return 0;

    int resultado = 0;
    for (int i = 0; i < qO && resultado == 0; i++) {
        if (sequenciaDescendenteMesmoNaipe(&matriz[origem][i], qO - i)) {
            if (qD == 0 ||
                compararCartasSS(matriz[origem][i], matriz[destino][qD-1])) {
                resultado = qO - i;
            }
        }
    }
    return resultado;
}

int moverCartas(Carta matriz[SCOLUNAS][52], int origem, int destino, int numCartas) {
    int cartasMov = verificarJogadaValida(matriz, origem, destino);
    if (cartasMov < numCartas || numCartas == 0) return 0;
    int qO = contaCartasColuna(matriz, origem);
    int qD = contaCartasColuna(matriz, destino);
    int i = qO - numCartas;
    for (int j = 0; j < numCartas; j++) {
        matriz[destino][qD] = matriz[origem][i];
        matriz[origem][i].visivel = 0;
        i++;
        qD++;
    }
    return 1;
}

/* ==================================================================
 * FUNDAÇÕES E VITÓRIA
 * ================================================================== */

/* Verifica se uma coluna específica tem uma sequência completa K..A. */
static int colunaTemSequenciaCompleta(Carta matriz[SCOLUNAS][52], int i) {
    int qC = contaCartasColuna(matriz, i);
    if (qC < 13) return 0;
    int inicio = qC - 13;
    if (matriz[i][inicio].valor != REI) return 0;
    return sequenciaDescendenteMesmoNaipe(&matriz[i][inicio], 13);
}

int verificarSequenciaCompleta(Carta matriz[SCOLUNAS][52]) {
    int col = -1;
    for (int i = 0; i < SCOLUNAS && col == -1; i++) {
        if (colunaTemSequenciaCompleta(matriz, i)) col = i;
    }
    return col;
}

/* Encontra a primeira fundação livre (que ainda não tem o Ás). */
static int proximaFundacaoLivre(Carta fundacoes[4]) {
    int idx = -1;
    for (int i = 0; i < 4 && idx == -1; i++) {
        if (fundacoes[i].valor != AS) idx = i;
    }
    return idx;
}

int moverParaFundacao(Carta matriz[SCOLUNAS][52], Carta fundacoes[4]) {
    int col = verificarSequenciaCompleta(matriz);
    if (col == -1) return 0;
    int idx = proximaFundacaoLivre(fundacoes);
    if (idx == -1) return 0;

    int qC = contaCartasColuna(matriz, col);
    fundacoes[idx] = matriz[col][qC - 1];
    for (int i = qC - 13; i < qC; i++) {
        matriz[col][i].visivel = 0;
    }
    return 1;
}

int verificarVitoria(Carta fundacoes[4]) {
    int ok = 1;
    for (int i = 0; i < 4 && ok == 1; i++) {
        if (fundacoes[i].valor != AS) ok = 0;
    }
    return ok;
}

/* ==================================================================
 * PROCESSAMENTO DE JOGADA E FIM DE JOGO
 * ================================================================== */

/* Verifica entradas básicas; emite mensagem se inválido. */
static int colunasValidas(int o, int d) {
    if (o < 0 || o > 9 || d < 0 || d > 9 || o == d) {
        printf("Coluna invalida. Tente novamente.\n");
        return 0;
    }
    return 1;
}

int processarJogadaSSimon(Carta matriz[SCOLUNAS][52], Carta fundacoes[4],
                          int origem, int destino, int numcartas) {
    if (colunasValidas(origem, destino) == 0) return 1;
    int cartasJog = verificarJogadaValida(matriz, origem, destino);
    if (cartasJog == 0 || numcartas > cartasJog) {
        printf("Esse numero de cartas nao pode ser jogado. Tente novamente.\n");
        return 1;
    }
    moverCartas(matriz, origem, destino, numcartas);
    if (moverParaFundacao(matriz, fundacoes)) {
        printf("Sequencia completa movida para a fundacao!\n");
    }
    return 0;
}

int fimJogoS(Carta matriz[SCOLUNAS][52]) {
    int fim = 1;
    for (int o = 0; o <= 9 && fim == 1; o++) {
        for (int d = 0; d <= 9 && fim == 1; d++) {
            if (verificarJogadaValida(matriz, o, d) != 0) fim = 0;
        }
    }
    return fim;
}

/* ==================================================================
 * CICLO PRINCIPAL
 * ================================================================== */

/* Pede ao utilizador a coluna de origem; 10 = sair. */
static int pedirOrigem(void) {
    int o = 0;
    printf("Coluna de origem (0 a 9), 10 para sair: ");
    if (scanf("%d", &o) != 1) o = 10;
    return o;
}

/* Realiza um turno: pede dados e processa. Devolve a origem. */
static int turnoSSimon(Carta matriz[SCOLUNAS][52], Carta fundacoes[4]) {
    mostrarTabuleiroSSimon(matriz, fundacoes);
    int origem = pedirOrigem();
    if (origem != 10) {
        int destino = 0, numCartas = 0;
        escolhaColunas(&destino, &numCartas);
        processarJogadaSSimon(matriz, fundacoes, origem, destino, numCartas);
    }
    return origem;
}

void jogoSSimon(void) {
    Baralho b;
    Carta matriz[SCOLUNAS][52];
    Carta fundacoes[4];
    int origem = 0;
    inicializarJogoSSimon(&b, matriz, fundacoes);

    while (origem != 10 && fimJogoS(matriz) == 0 && verificarVitoria(fundacoes) == 0) {
        origem = turnoSSimon(matriz, fundacoes);
    }
    mostrarTabuleiroSSimon(matriz, fundacoes);
    fraseFimJogo(matriz, fundacoes, origem);
}
