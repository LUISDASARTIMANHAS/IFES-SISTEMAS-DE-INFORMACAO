/**
 * @file exportador.h
 * @brief Exporta execucoes e historico do A* para arquivo JS consumido pelo visualizador web.
 *
 * Aluno: Luis Augusto de Souza
 * Disciplina: Matematica Discreta — Teoria dos Grafos | IFES Campus Colatina
 */

#ifndef EXPORTADOR_H
#define EXPORTADOR_H

#include "astar.h"
#include <stdio.h>

typedef struct {
    FILE *arquivo;
    int qtd_execucoes;
    int codigos_anexados;
} ExportadorJS;

/**
 * @brief Inicia a exportacao criando o arquivo JS com o mapa base.
 *
 * @param exp Ponteiro para o estado do exportador.
 * @param caminho Caminho do arquivo de saida (ex.: "web/dados_astar.js").
 * @param grid Matriz do mapa 10x12.
 * @return int 1 em caso de sucesso, 0 se nao for possivel abrir o arquivo.
 */
int exportador_iniciar(
    ExportadorJS *exp,
    const char *caminho,
    const int grid[GRID_LINHAS][GRID_COLUNAS]
);

/**
 * @brief Grava uma execucao completa (metricas, rota e passos) no arquivo JS.
 *
 * @param exp Ponteiro para o exportador iniciado.
 * @param titulo Nome descritivo do cenario.
 * @param rA Linha da origem.
 * @param cA Coluna da origem.
 * @param rB Linha do destino.
 * @param cB Coluna do destino.
 * @param res Resultado final da busca.
 * @param hist Historico passo a passo da busca (pode ser NULL).
 */
void exportador_registrar_execucao(
    ExportadorJS *exp,
    const char *titulo,
    int rA,
    int cA,
    int rB,
    int cB,
    const ResultadoAStar *res,
    const HistoricoBusca *hist
);

/**
 * @brief Anexa o conteudo dos arquivos-fonte C ao objeto JS para exibicao no PDF.
 *
 * @param exp Ponteiro para o exportador iniciado.
 * @param caminhos Vetor de caminhos de arquivos relativos a raiz do projeto.
 * @param quantidade Numero de arquivos no vetor.
 */
void exportador_anexar_codigos(
    ExportadorJS *exp,
    const char *const caminhos[],
    int quantidade
);

/**
 * @brief Fecha a estrutura JSON/JS e o arquivo de saida.
 *
 * @param exp Ponteiro para o exportador.
 */
void exportador_finalizar(ExportadorJS *exp);

#endif /* EXPORTADOR_H */
