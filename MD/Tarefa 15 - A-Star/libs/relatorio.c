/**
 * @file relatorio.c
 * @brief Funcoes de formatacao e exibicao no terminal dos resultados do algoritmo A*.
 *
 * Aluno: Luis Augusto de Souza
 * Disciplina: Matematica Discreta — Teoria dos Grafos | IFES Campus Colatina
 */

#include "relatorio.h"
#include <stdio.h>

typedef enum {
    DIR_NENHUMA = -1,
    DIR_CIMA = 0,
    DIR_BAIXO = 1,
    DIR_ESQUERDA = 2,
    DIR_DIREITA = 3
} Direcao;

/**
 * @brief Converte um deslocamento (dr, dc) em uma direcao ortogonal.
 *
 * @param dr Variacao de linha.
 * @param dc Variacao de coluna.
 * @return Direcao correspondente ou DIR_NENHUMA.
 */
static Direcao obter_direcao(int dr, int dc) {
    if (dr == -1 && dc == 0) return DIR_CIMA;
    if (dr == 1 && dc == 0)  return DIR_BAIXO;
    if (dr == 0 && dc == -1) return DIR_ESQUERDA;
    if (dr == 0 && dc == 1)  return DIR_DIREITA;
    return DIR_NENHUMA;
}

/**
 * @brief Retorna o nome textual de uma direcao ortogonal.
 *
 * @param dir Direcao enumerada.
 * @return const char* Nome em maiusculas para o plano de navegacao.
 */
static const char *nome_direcao(Direcao dir) {
    switch (dir) {
        case DIR_CIMA:     return "CIMA";
        case DIR_BAIXO:    return "BAIXO";
        case DIR_ESQUERDA: return "ESQUERDA";
        case DIR_DIREITA:  return "DIREITA";
        default:           return "DESCONHECIDA";
    }
}

/**
 * @brief Imprime a sequencia completa de coordenadas da rota reconstruida.
 *
 * @param resultado Estrutura contendo a rota.
 */
static void imprimir_rota_coordenadas(const ResultadoAStar *resultado) {
    printf("Rota: ");
    for (int i = 0; i < resultado->qtd_passos; i++) {
        printf("(%d,%d)", resultado->rota_r[i], resultado->rota_c[i]);
        if (i < resultado->qtd_passos - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}

/**
 * @brief Imprime o plano de navegacao ortogonal com contagem de passos e curvas de 90 graus.
 *
 * @param resultado Estrutura contendo a rota reconstruida.
 */
static void imprimir_plano_navegacao(const ResultadoAStar *resultado) {
    printf("Plano de Navegacao: ");

    if (resultado->qtd_passos <= 1) {
        printf("ORIGEM JA E O DESTINO (0 passos)\n");
        return;
    }

    Direcao dir_atual = DIR_NENHUMA;
    int contagem_dir = 0;
    int primeiro_segmento = 1;

    for (int i = 0; i < resultado->qtd_passos - 1; i++) {
        int dr = resultado->rota_r[i + 1] - resultado->rota_r[i];
        int dc = resultado->rota_c[i + 1] - resultado->rota_c[i];
        Direcao nova_dir = obter_direcao(dr, dc);

        if (dir_atual == DIR_NENHUMA) {
            dir_atual = nova_dir;
            contagem_dir = 1;
        } else if (nova_dir == dir_atual) {
            contagem_dir++;
        } else {
            if (!primeiro_segmento) {
                printf(" -> ");
            }
            printf("%s (%dx) -> [CURVA 90]", nome_direcao(dir_atual), contagem_dir);
            primeiro_segmento = 0;
            dir_atual = nova_dir;
            contagem_dir = 1;
        }
    }

    if (!primeiro_segmento) {
        printf(" -> ");
    }
    printf("%s (%dx)\n", nome_direcao(dir_atual), contagem_dir);
}

/**
 * @brief Descreve o motivo da escolha do A* ao avancar de (pr, pc) para (r, c).
 */
static const char *motivo_escolha_astar(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int passo,
    int pr,
    int pc,
    int r,
    int c,
    int rB,
    int cB,
    int qtd_passos
) {
    if (passo == 0) {
        return "Origem A (inicio da busca)";
    }

    int h_prev = heuristica_manhattan(pr, pc, rB, cB);
    int h_atual = heuristica_manhattan(r, c, rB, cB);

    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    int bloqueio_direto = 0;

    for (int k = 0; k < 4; k++) {
        int vr = pr + dr[k];
        int vc = pc + dc[k];
        if (vr >= 0 && vr < GRID_LINHAS && vc >= 0 && vc < GRID_COLUNAS) {
            if (grid[vr][vc] == 1 && heuristica_manhattan(vr, vc, rB, cB) < h_prev) {
                bloqueio_direto = 1;
                break;
            }
        }
    }

    if (passo == qtd_passos - 1) {
        return "Destino B atingido (h=0, custo minimo)";
    }
    if (h_atual < h_prev) {
        return bloqueio_direto
            ? "Avanca p/ B desviando de # (w=+inf); menor f"
            : "Segue linha reta heuristica (menor f, reduz h)";
    }
    return "Contorno de obstaculo # (w=+inf): menor f livre";
}

/**
 * @brief Imprime tabela com os pesos g, h, f e justificativa de cada passo da rota.
 */
static void imprimir_pesos_rota(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rB,
    int cB,
    const ResultadoAStar *resultado
) {
    printf("\nPesos da Rota (f(n) = g(n) + h(n) | h=Manhattan em linha reta, ignora # | # = w:+inf):\n");
    printf("Passo | Celula  |  g  |  h  |  f  | Motivo da Escolha pelo A*\n");
    printf("------+---------+-----+-----+-----+---------------------------------------------------\n");

    for (int i = 0; i < resultado->qtd_passos; i++) {
        int r = resultado->rota_r[i];
        int c = resultado->rota_c[i];
        int g = i;
        int h = heuristica_manhattan(r, c, rB, cB);
        int f = g + h;
        int pr = (i > 0) ? resultado->rota_r[i - 1] : r;
        int pc = (i > 0) ? resultado->rota_c[i - 1] : c;

        const char *motivo = motivo_escolha_astar(
            grid, i, pr, pc, r, c, rB, cB, resultado->qtd_passos
        );
        printf("%5d | (%2d,%2d) | %3d | %3d | %3d | %s\n", i, r, c, g, h, f, motivo);
    }
}

/**
 * @brief Determina o caractere ASCII que representa uma celula no mapa visual.
 *
 * @param grid Matriz do mapa.
 * @param r Linha da celula.
 * @param c Coluna da celula.
 * @param rA Linha da origem A.
 * @param cA Coluna da origem A.
 * @param rB Linha do destino B.
 * @param cB Coluna do destino B.
 * @param resultado Estrutura com marcadores da rota.
 * @return char Simbolo ASCII correspondente ('A', 'B', '#', '*' ou '.').
 */
static char simbolo_celula_ascii(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int r,
    int c,
    int rA,
    int cA,
    int rB,
    int cB,
    const ResultadoAStar *resultado
) {
    if (r == rA && c == cA) {
        return 'A';
    }
    if (r == rB && c == cB) {
        return 'B';
    }
    if (grid[r][c] == 1) {
        return '#';
    }
    if (resultado->status == ASTAR_CAMINHO_ENCONTRADO && resultado->no_caminho[r][c]) {
        return '*';
    }
    return '.';
}

/**
 * @brief Imprime o grid completo em ASCII com A, B, #, . e *.
 *
 * @param grid Matriz do mapa.
 * @param rA Linha da origem A.
 * @param cA Coluna da origem A.
 * @param rB Linha do destino B.
 * @param cB Coluna do destino B.
 * @param resultado Estrutura com os marcadores da rota.
 */
static void imprimir_mapa_ascii(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    const ResultadoAStar *resultado
) {
    printf("\nMapa Visual (A=Origem, B=Destino, #=Obstaculo, .=Livre, *=Rota):\n");
    printf("     ");
    for (int c = 0; c < GRID_COLUNAS; c++) {
        printf("%2d ", c);
    }
    printf("\n");

    for (int r = 0; r < GRID_LINHAS; r++) {
        printf("%2d   ", r);
        for (int c = 0; c < GRID_COLUNAS; c++) {
            char simbolo = simbolo_celula_ascii(grid, r, c, rA, cA, rB, cB, resultado);
            printf(" %c ", simbolo);
        }
        printf("\n");
    }
}

void imprimir_relatorio_astar(
    const int grid[GRID_LINHAS][GRID_COLUNAS],
    int rA,
    int cA,
    int rB,
    int cB,
    const ResultadoAStar *resultado
) {
    printf("============================================================\n");
    printf("Origem A: (%d, %d) -> Destino B: (%d, %d)\n", rA, cA, rB, cB);

    if (resultado->status == ASTAR_ENTRADA_INVALIDA) {
        printf("Status: ERRO - Origem ou destino fora dos limites ou sobre obstaculo (#).\n");
        printf("============================================================\n\n");
        return;
    }

    if (resultado->status == ASTAR_SEM_CAMINHO) {
        printf("Status: Caminho inalcancavel! Nos fechados (A*): %d\n", resultado->nos_fechados);
        imprimir_mapa_ascii(grid, rA, cA, rB, cB, resultado);
        printf("============================================================\n\n");
        return;
    }

    printf("Caminho encontrado! Custo total: %d passos | Nos fechados (A*): %d\n",
           resultado->custo_total, resultado->nos_fechados);

    imprimir_rota_coordenadas(resultado);
    imprimir_plano_navegacao(resultado);
    imprimir_pesos_rota(grid, rB, cB, resultado);
    imprimir_mapa_ascii(grid, rA, cA, rB, cB, resultado);
    printf("============================================================\n\n");
}
