/**
 * @file relatorio.h
 * @brief Interface para exibicao de relatorios, comandos ortogonais e mapa ASCII do A*.
 *
 * Aluno: Luis Augusto de Souza
 * Disciplina: Matematica Discreta — Teoria dos Grafos | IFES Campus Colatina
 */

#ifndef RELATORIO_H
#define RELATORIO_H

#include "astar.h"

/**
 * @brief Imprime o relatorio completo da busca (status, metricas, rota, comandos e mapa ASCII).
 *
 * @param grid Matriz do mapa.
 * @param rA Linha da origem A.
 * @param cA Coluna da origem A.
 * @param rB Linha do destino B.
 * @param cB Coluna do destino B.
 * @param resultado Estrutura preenchida por executar_astar().
 */
void imprimir_relatorio_astar(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    const ResultadoAStar *resultado
);

#endif /* RELATORIO_H */
