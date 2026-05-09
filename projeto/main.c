#include <stdio.h>
#include <locale.h>
#include "jogoGolf.h"
#include "jogoSSimon.h"
#include "motor.h"
#include "interface.h"

/* ------------------------------------------------------------------
 * Ponto de entrada do Sistema Universal de Paciências.
 * Apresenta um menu com as Fases 2 e 3 e delega cada opção ao
 * respectivo módulo.
 * ------------------------------------------------------------------ */

static void imprimirMenu(void) {
    printf("\n============================================\n");
    printf("        SISTEMA UNIVERSAL DE PACIENCIAS     \n");
    printf("============================================\n");
    printf("1. Jogar Golf (Fase 2)\n");
    printf("2. Jogar Simple Simon (Fase 2)\n");
    printf("3. Jogo Dinamico / DSL (Fase 3)\n");
    printf("4. Sair\n");
    printf("============================================\n");
    printf("Escolha a opcao: ");
}

/* Executa o jogo da Fase 2 indicado. */
static void executarJogosFase2(int opcao) {
    if (opcao == 1) {
        temaGolf();
        jogoGolf();
    } else if (opcao == 2) {
        temaSSimon();
        jogoSSimon();
    }
}

/* Processa a opção escolhida. Devolve 1 se o ciclo deve continuar,
 * 0 se o utilizador pediu para sair. */
static int processarEscolha(int opcao) {
    int continuar = 1;
    if (opcao == 1 || opcao == 2) {
        executarJogosFase2(opcao);
    } else if (opcao == 3) {
        iniciarMotorUniversal();
    } else if (opcao == 4) {
        printf("Obrigado por jogar!\n");
        continuar = 0;
    } else {
        printf("Opcao invalida!\n");
    }
    return continuar;
}

int main(void) {
    setlocale(LC_ALL, "pt_PT.UTF-8");
    int opcao = 0;
    int continuar = 1;
    while (continuar == 1) {
        imprimirMenu();
        if (scanf("%d", &opcao) == 1) {
            continuar = processarEscolha(opcao);
        } else {
            printf("Erro na entrada de dados. A encerrar...\n");
            continuar = 0;
        }
    }
    return 0;
}
