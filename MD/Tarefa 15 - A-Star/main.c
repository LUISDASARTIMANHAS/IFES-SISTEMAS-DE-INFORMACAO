/**
 * @file main.c
 * @brief Executa os 4 cenarios obrigatorios do trabalho e permite entrada personalizada.
 *
 * Aluno: Luis Augusto de Souza
 * Instituicao: IFES Campus Colatina
 * Curso: Bacharelado em Sistemas de Informacao
 * Disciplina: Matematica Discreta — Teoria dos Grafos
 * Professor: Eduardo Max Amaro Amaral
 *
 * Compilacao (a partir da raiz do projeto):
 *   gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude main.c libs/astar.c libs/relatorio.c libs/exportador.c -o planejador-astar
 *
 * Uso opcional com coordenadas personalizadas:
 *   ./planejador-astar rA cA rB cB
 *   ./planejador-astar --stdin < entrada.txt
 *   ./planejador-astar --aleatorio
 */

#include "astar.h"
#include "exportador.h"
#include "relatorio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    const char *titulo;
    int rA;
    int cA;
    int rB;
    int cB;
} CenarioTeste;

/**
 * @brief Roda um cenario de teste, imprime seu relatorio e registra no exportador JS.
 *
 * @param grid Mapa oficial 10x12.
 * @param cenario Dados do teste (titulo e coordenadas).
 * @param exp Exportador opcional para visualizacao web (pode ser NULL).
 * @param hist Buffer opcional para historico de passos (pode ser NULL).
 */
static void rodar_cenario(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    CenarioTeste cenario,
    ExportadorJS *exp,
    HistoricoBusca *hist
) {
    ResultadoAStar res;
    printf(">>> %s <<<\n", cenario.titulo);
    executar_astar_com_historico(grid, cenario.rA, cenario.cA, cenario.rB, cenario.cB, &res, hist);
    imprimir_relatorio_astar(grid, cenario.rA, cenario.cA, cenario.rB, cenario.cB, &res);

    if (exp && exp->arquivo) {
        exportador_registrar_execucao(
            exp, cenario.titulo, cenario.rA, cenario.cA, cenario.rB, cenario.cB, &res, hist
        );
    }
}

/**
 * @brief Executa os 4 cenarios obrigatorios definidos na especificacao (ida e volta).
 *
 * @param grid Mapa oficial 10x12.
 * @param exp Exportador opcional para visualizacao web.
 * @param hist Buffer opcional para historico de passos.
 */
static void executar_cenarios_obrigatorios(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    ExportadorJS *exp,
    HistoricoBusca *hist
) {
    static const CenarioTeste cenarios[4] = {
        {"Teste 1 - Caminho com contorno (Ida A -> B)", 0, 0, 4, 5},
        {"Teste 1 - Caminho com contorno (Volta B -> A)", 4, 5, 0, 0},
        {"Teste 2 - Travessia longa (Ida A -> B)", 0, 0, 9, 11},
        {"Teste 2 - Travessia longa (Volta B -> A)", 9, 11, 0, 0}
    };

    for (int i = 0; i < 4; i++) {
        rodar_cenario(grid, cenarios[i], exp, hist);
    }
}

/**
 * @brief Processa entradas personalizadas via argumentos de linha de comando ou --stdin.
 *
 * @param argc Quantidade de argumentos.
 * @param argv Vetor de argumentos.
 * @param grid Mapa oficial 10x12.
 * @param exp Exportador opcional para visualizacao web.
 * @param hist Buffer opcional para historico de passos.
 */
static void processar_entradas_extras(
    int argc,
    char *argv[],
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    ExportadorJS *exp,
    HistoricoBusca *hist
) {
    if (argc == 5) {
        CenarioTeste entrada_cli = {
            "Consulta personalizada (CLI)",
            atoi(argv[1]),
            atoi(argv[2]),
            atoi(argv[3]),
            atoi(argv[4])
        };
        rodar_cenario(grid, entrada_cli, exp, hist);
        return;
    }

    if (argc == 2 && strcmp(argv[1], "--stdin") == 0) {
        int rA, cA, rB, cB;
        while (scanf("%d %d", &rA, &cA) == 2 && scanf("%d %d", &rB, &cB) == 2) {
            CenarioTeste entrada_stdin = {"Consulta personalizada (stdin)", rA, cA, rB, cB};
            rodar_cenario(grid, entrada_stdin, exp, hist);
        }
        return;
    }

    if (argc == 2 && strcmp(argv[1], "--aleatorio") == 0) {
        int livres_r[GRID_LINHAS * GRID_COLUNAS];
        int livres_c[GRID_LINHAS * GRID_COLUNAS];
        int qtd_livres = 0;

        for (int r = 0; r < GRID_LINHAS; r++) {
            for (int c = 0; c < GRID_COLUNAS; c++) {
                if (grid[r][c] == 0) {
                    livres_r[qtd_livres] = r;
                    livres_c[qtd_livres] = c;
                    qtd_livres++;
                }
            }
        }

        if (qtd_livres >= 2) {
            srand((unsigned int)time(NULL));
            int idxA = rand() % qtd_livres;
            int idxB = rand() % (qtd_livres - 1);
            if (idxB >= idxA) {
                idxB++;
            }
            CenarioTeste entrada_aleat = {
                "Consulta aleatoria (A e B sorteados)",
                livres_r[idxA],
                livres_c[idxA],
                livres_r[idxB],
                livres_c[idxB]
            };
            rodar_cenario(grid, entrada_aleat, exp, hist);
        }
    }
}

int main(int argc, char *argv[]) {
    int mapa[GRID_LINHAS][GRID_COLUNAS];
    carregar_mapa_oficial(mapa);

    ExportadorJS exp;
    HistoricoBusca *hist = NULL;

    if (exportador_iniciar(&exp, "web/dados_astar.js", (const int (*)[GRID_COLUNAS])mapa)) {
        hist = (HistoricoBusca *)malloc(sizeof(HistoricoBusca));
    }

    executar_cenarios_obrigatorios((const int (*)[GRID_COLUNAS])mapa, &exp, hist);
    processar_entradas_extras(argc, argv, (const int (*)[GRID_COLUNAS])mapa, &exp, hist);

    static const char *const arquivos_fonte[] = {
        "include/astar.h",
        "include/relatorio.h",
        "include/exportador.h",
        "libs/astar.c",
        "libs/relatorio.c",
        "libs/exportador.c",
        "main.c",
        "web/visualizador.html"
    };
    exportador_anexar_codigos(
        &exp,
        arquivos_fonte,
        (int)(sizeof(arquivos_fonte) / sizeof(arquivos_fonte[0]))
    );

    exportador_finalizar(&exp);
    free(hist);

    return 0;
}
