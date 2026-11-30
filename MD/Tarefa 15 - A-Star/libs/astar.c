/**
 * @file astar.c
 * @brief Implementacao modular do planejador de rotas em grid com algoritmo A*.
 *
 * Aluno: Luis Augusto de Souza
 * Disciplina: Matematica Discreta — Teoria dos Grafos | IFES Campus Colatina
 */

#include "astar.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define CUSTO_INFINITO (INT_MAX / 4)

static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

/**
 * @brief Verifica se uma coordenada esta dentro dos limites do grid.
 *
 * @param r Linha.
 * @param c Coluna.
 * @return int 1 se valida, 0 caso contrario.
 */
static int dentro_dos_limites(int r, int c) {
    return (r >= 0 && r < GRID_LINHAS && c >= 0 && c < GRID_COLUNAS);
}

/**
 * @brief Valida se origem e destino estao dentro do grid e em celulas livres.
 *
 * @param grid Matriz do mapa (0 = livre, 1 = obstaculo).
 * @param rA Linha da origem.
 * @param cA Coluna da origem.
 * @param rB Linha do destino.
 * @param cB Coluna do destino.
 * @return int 1 se ambos os pontos sao validos, 0 caso contrario.
 */
static int validar_entrada(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB
) {
    if (!dentro_dos_limites(rA, cA) || !dentro_dos_limites(rB, cB)) {
        return 0;
    }
    return (grid[rA][cA] == 0 && grid[rB][cB] == 0);
}

/**
 * @brief Inicializa todas as celulas da grade de busca e insere a origem na Lista Aberta.
 *
 * @param grade Matriz de celulas do algoritmo A*.
 * @param rA Linha da origem.
 * @param cA Coluna da origem.
 * @param rB Linha do destino (usada para pre-calcular h).
 * @param cB Coluna do destino.
 */
static void inicializar_grade(
    Celula grade[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB
) {
    for (int r = 0; r < GRID_LINHAS; r++) {
        for (int c = 0; c < GRID_COLUNAS; c++) {
            grade[r][c].r = r;
            grade[r][c].c = c;
            grade[r][c].g = CUSTO_INFINITO;
            grade[r][c].h = heuristica_manhattan(r, c, rB, cB);
            grade[r][c].f = CUSTO_INFINITO;
            grade[r][c].pai_r = -1;
            grade[r][c].pai_c = -1;
            grade[r][c].aberta = 0;
            grade[r][c].fechada = 0;
        }
    }

    grade[rA][cA].g = 0;
    grade[rA][cA].f = grade[rA][cA].h;
    grade[rA][cA].aberta = 1;
}

/**
 * @brief Seleciona na Lista Aberta a celula nao fechada com menor f(n).
 *
 * Em caso de empate em f(n), prioriza a celula com menor heuristica h(n).
 *
 * @param grade Matriz de celulas do A*.
 * @param melhor_r Ponteiro de saida para a linha selecionada (-1 se vazia).
 * @param melhor_c Ponteiro de saida para a coluna selecionada (-1 se vazia).
 * @return int 1 se encontrou celula aberta, 0 se a Lista Aberta esta vazia.
 */
static int selecionar_menor_f(
    const Celula grade[GRID_LINHAS][GRID_COLUNAS],
    int *melhor_r,
    int *melhor_c
) {
    int menor_f = INT_MAX;
    *melhor_r = -1;
    *melhor_c = -1;

    for (int r = 0; r < GRID_LINHAS; r++) {
        for (int c = 0; c < GRID_COLUNAS; c++) {
            if (!grade[r][c].aberta || grade[r][c].fechada) {
                continue;
            }
            if (grade[r][c].f < menor_f ||
                (grade[r][c].f == menor_f && grade[r][c].h < grade[*melhor_r][*melhor_c].h)) {
                menor_f = grade[r][c].f;
                *melhor_r = r;
                *melhor_c = c;
            }
        }
    }

    return (*melhor_r != -1);
}

/**
 * @brief Avalia e relaxa os 4 vizinhos ortogonais da celula atual.
 *
 * @param grid Matriz do mapa (0 = livre, 1 = obstaculo).
 * @param grade Matriz de celulas do A*.
 * @param atual_r Linha da celula atualmente expandida.
 * @param atual_c Coluna da celula atualmente expandida.
 */
static void expandir_vizinhos(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    Celula grade[GRID_LINHAS][GRID_COLUNAS],
    int atual_r,
    int atual_c
) {
    for (int i = 0; i < 4; i++) {
        int vr = atual_r + DR[i];
        int vc = atual_c + DC[i];

        if (!dentro_dos_limites(vr, vc)) {
            continue;
        }
        if (grid[vr][vc] == 1 || grade[vr][vc].fechada) {
            continue;
        }

        int tentativo_g = grade[atual_r][atual_c].g + 1;

        if (!grade[vr][vc].aberta || tentativo_g < grade[vr][vc].g) {
            grade[vr][vc].pai_r = atual_r;
            grade[vr][vc].pai_c = atual_c;
            grade[vr][vc].g = tentativo_g;
            grade[vr][vc].f = tentativo_g + grade[vr][vc].h;
            grade[vr][vc].aberta = 1;
        }
    }
}

/**
 * @brief Registra o estado atual da grade em um snapshot do historico.
 *
 * @param grade Matriz de celulas do A*.
 * @param atual_r Linha da celula fechada neste passo.
 * @param atual_c Coluna da celula fechada neste passo.
 * @param historico Estrutura de historico a ser atualizada.
 */
static void registrar_passo_historico(
    const Celula grade[GRID_LINHAS][GRID_COLUNAS],
    int atual_r,
    int atual_c,
    HistoricoBusca *historico
) {
    if (!historico || historico->total_passos >= MAX_PASSOS_BUSCA) {
        return;
    }

    PassoBusca *passo = &historico->passos[historico->total_passos];
    passo->atual_r = atual_r;
    passo->atual_c = atual_c;

    for (int r = 0; r < GRID_LINHAS; r++) {
        for (int c = 0; c < GRID_COLUNAS; c++) {
            if (r == atual_r && c == atual_c) {
                passo->estado[r][c] = 3;
            } else if (grade[r][c].fechada) {
                passo->estado[r][c] = 2;
            } else if (grade[r][c].aberta) {
                passo->estado[r][c] = 1;
            } else {
                passo->estado[r][c] = 0;
            }

            passo->h[r][c] = grade[r][c].h;
            if (grade[r][c].g < CUSTO_INFINITO) {
                passo->g[r][c] = grade[r][c].g;
                passo->f[r][c] = grade[r][c].f;
            } else {
                passo->g[r][c] = -1;
                passo->f[r][c] = -1;
            }
        }
    }

    historico->total_passos++;
}

/**
 * @brief Reconstroi a rota da origem A ate o destino B seguindo os predecessores.
 *
 * @param grade Matriz de celulas do A*.
 * @param rA Linha de origem.
 * @param cA Coluna de origem.
 * @param rB Linha de destino.
 * @param cB Coluna de destino.
 * @param resultado Estrutura de saida preenchida com rota e marcadores.
 */
static void reconstruir_caminho(
    const Celula grade[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    ResultadoAStar *resultado
) {
    int reverso_r[GRID_LINHAS * GRID_COLUNAS];
    int reverso_c[GRID_LINHAS * GRID_COLUNAS];
    int tamanho = 0;

    int atual_r = rB;
    int atual_c = cB;

    while (!(atual_r == rA && atual_c == cA)) {
        reverso_r[tamanho] = atual_r;
        reverso_c[tamanho] = atual_c;
        tamanho++;

        int prev_r = grade[atual_r][atual_c].pai_r;
        int prev_c = grade[atual_r][atual_c].pai_c;
        atual_r = prev_r;
        atual_c = prev_c;
    }

    reverso_r[tamanho] = rA;
    reverso_c[tamanho] = cA;
    tamanho++;

    resultado->qtd_passos = tamanho;
    memset(resultado->no_caminho, 0, sizeof(resultado->no_caminho));

    for (int i = 0; i < tamanho; i++) {
        int r = reverso_r[tamanho - 1 - i];
        int c = reverso_c[tamanho - 1 - i];
        resultado->rota_r[i] = r;
        resultado->rota_c[i] = c;
        resultado->no_caminho[r][c] = 1;
    }
}

void carregar_mapa_oficial(int destino[GRID_LINHAS][GRID_COLUNAS]) {
    static const int mapa_padrao[GRID_LINHAS][GRID_COLUNAS] = {
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0}
    };

    memcpy(destino, mapa_padrao, sizeof(mapa_padrao));
}

int heuristica_manhattan(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

void executar_astar_com_historico(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    ResultadoAStar *resultado,
    HistoricoBusca *historico
) {
    Celula grade[GRID_LINHAS][GRID_COLUNAS];
    memset(resultado, 0, sizeof(*resultado));
    resultado->custo_total = -1;

    if (historico) {
        historico->total_passos = 0;
    }

    if (!validar_entrada(grid, rA, cA, rB, cB)) {
        resultado->status = ASTAR_ENTRADA_INVALIDA;
        return;
    }

    inicializar_grade(grade, rA, cA, rB, cB);

    while (1) {
        int melhor_r = -1;
        int melhor_c = -1;

        if (!selecionar_menor_f((const Celula (*)[GRID_COLUNAS])grade, &melhor_r, &melhor_c)) {
            resultado->status = ASTAR_SEM_CAMINHO;
            return;
        }

        grade[melhor_r][melhor_c].aberta = 0;
        grade[melhor_r][melhor_c].fechada = 1;
        resultado->nos_fechados++;

        if (melhor_r == rB && melhor_c == cB) {
            registrar_passo_historico((const Celula (*)[GRID_COLUNAS])grade, melhor_r, melhor_c, historico);
            resultado->status = ASTAR_CAMINHO_ENCONTRADO;
            resultado->custo_total = grade[melhor_r][melhor_c].g;
            reconstruir_caminho((const Celula (*)[GRID_COLUNAS])grade, rA, cA, rB, cB, resultado);
            return;
        }

        expandir_vizinhos(grid, grade, melhor_r, melhor_c);
        registrar_passo_historico((const Celula (*)[GRID_COLUNAS])grade, melhor_r, melhor_c, historico);
    }
}

void executar_astar(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    ResultadoAStar *resultado
) {
    executar_astar_com_historico(grid, rA, cA, rB, cB, resultado, NULL);
}
