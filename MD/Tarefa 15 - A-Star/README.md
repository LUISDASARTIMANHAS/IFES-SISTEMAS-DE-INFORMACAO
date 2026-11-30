<div align="center">

# Planejador de Caminhos em Grid com Algoritmo A*

**Trabalho Computacional — Teoria dos Grafos & Matemática Discreta**

[![Licença: GPL v3](https://img.shields.io/badge/Licen%C3%A7a-GPLv3-blue.svg)](LICENSE)
[![Linguagem: C](https://img.shields.io/badge/Linguagem-C11-A8B9CC.svg)](#tecnologias-e-conceitos)
[![Instituição: IFES](https://img.shields.io/badge/IFES-Campus%20Colatina-2F855A.svg)](#contexto-acad%C3%AAmico)
[![Status: Implementado em C11](https://img.shields.io/badge/Status-Implementado%20em%20C11-brightgreen.svg)](#estrutura-do-projeto)

Planejador de rotas em Linguagem C para robô autônomo em mapas bidimensionais discretizados (grid), utilizando busca informada com o algoritmo **A\* (A-Estrela)**, vizinhança ortogonal de Von Neumann e heurística de Distância de Manhattan.

</div>

---

## Índice

- [Sobre o Projeto](#sobre-o-projeto)
- [Fundamentação Teórica (A* vs. Dijkstra e Busca Gulosa)](#fundamentação-teórica-a-vs-dijkstra-e-busca-gulosa)
- [Modelagem do Grid e Regras de Navegação](#modelagem-do-grid-e-regras-de-navegação)
- [Mapa Oficial de Referência (10 × 12)](#mapa-oficial-de-referência-10--12)
- [Especificação de Entrada, Saída e Estruturas](#especificação-de-entrada-saída-e-estruturas)
- [Casos de Teste Obrigatórios](#casos-de-teste-obrigatórios)
- [Estrutura do Projeto e Compilação](#estrutura-do-projeto-e-compilação)
- [Requisitos de Entrega Acadêmica](#requisitos-de-entrega-acadêmica)
- [Tecnologias e Conceitos](#tecnologias-e-conceitos)
- [Materiais de Apoio](#materiais-de-apoio)
- [Contexto Acadêmico](#contexto-acadêmico)
- [Licença](#licença)

---

## Sobre o Projeto

Na robótica móvel e em jogos digitais, ambientes contínuos são discretizados em uma grade bidimensional $L \times C$, onde cada célula $(r, c)$ representa um vértice de um grafo implícito:

- **`0` (`.`)**: célula livre, transitável com custo unitário;
- **`1` (`#`)**: obstáculo ou parede intransponível (custo $w = +\infty$).

O objetivo do planejador é determinar o caminho mínimo seguro entre uma origem $A = (r_A, c_A)$ e um destino $B = (r_B, c_B)$ usando apenas movimentos ortogonais, reconstruir a trajetória completa e traduzi-la em comandos de navegação com detecção de curvas de 90°.

---

## Fundamentação Teórica (A* vs. Dijkstra e Busca Gulosa)

Proposto por Peter Hart, Nils Nilsson e Bertram Raphael (1968), o algoritmo **A\*** estende o algoritmo de Dijkstra ao combinar o custo real já percorrido com uma estimativa heurística até o objetivo:

$$f(n) = g(n) + h(n)$$

| Componente | Significado | Comportamento |
|---|---|---|
| $g(n)$ | Custo real acumulado da origem $A$ até a célula $n$ | Garante o controle exato da distância já percorrida |
| $h(n)$ | Estimativa heurística do custo restante de $n$ até $B$ | Direciona a busca em direção ao destino (afunilamento) |
| $f(n)$ | Custo total estimado passando por $n$ | Critério de seleção do próximo nó a ser fechado |

### Comparativo de Estratégias

- **Dijkstra ($h(n) = 0$):** expande apenas pelo menor $g(n)$, garantindo otimalidade, porém explorando em círculos ao redor da origem.
- **Busca Gulosa ($f(n) = h(n)$):** ignora o custo já percorrido $g(n)$, podendo escolher rotas subótimas ao ser atraída por atalhos aparentes.
- **Algoritmo A\* ($f(n) = g(n) + h(n)$):** equilibra custo real e estimativa, evitando desvios caros sem perder a otimalidade.

### Admissibilidade da Heurística de Manhattan

Como o robô só executa movimentos ortogonais (4 direções), a heurística utilizada é a **Distância de Manhattan**:

$$h(n) = |r - r_B| + |c - c_B|$$

> [!IMPORTANT]
> **Por que $h(n)$ ignora obstáculos?**
> A Distância de Manhattan é calculada em linha reta ortogonal como se não existissem paredes. Como contornar um muro exige sempre tantos ou mais passos que a distância direta, vale $0 \le h(n) \le h^*(n)$ para todo vértice $n$. Isso torna a heurística **admissível**, garantindo matematicamente que o A* encontre o caminho mínimo ótimo.

---

## Modelagem do Grid e Regras de Navegação

### 1. Vizinhança de Von Neumann (4 Direções)

A partir de uma célula $(r, c)$, são considerados apenas os 4 vizinhos ortogonais (movimentos diagonais são proibidos):

- **Norte (`CIMA`)**: $(r - 1, c)$
- **Sul (`BAIXO`)**: $(r + 1, c)$
- **Oeste (`ESQUERDA`)**: $(r, c - 1)$
- **Leste (`DIREITA`)**: $(r, c + 1)$

Cada deslocamento entre células livres adjacentes possui custo unitário `1` (ou `10`, caso se adote escala inteira equivalente).

### 2. Critério Formal para Obstáculos e Validação

1. **Bloqueio de obstáculos (`grid[r][c] == 1`):** células ocupadas possuem custo $w = +\infty$. Na expansão de vizinhos, qualquer coordenada fora dos limites da matriz ou marcada com `1` deve ser descartada imediatamente (nunca inserida na Lista Aberta).
2. **Validação de entrada:** se a origem $A$ ou o destino $B$ estiverem fora dos limites da matriz ou sobre uma célula ocupada (`1`), o programa deve encerrar exibindo uma mensagem de erro clara.
3. **Contorno automático de muros:** ao encontrar um obstáculo bloqueando o avanço direto, os nós vizinhos livres com menor $f(n)$ assumem prioridade na Lista Aberta, permitindo que o algoritmo contorne a parede com curvas de 90° até alcançar o destino.

---

## Mapa Oficial de Referência (10 × 12)

O cenário padrão de validação possui dimensões **10 × 12** (linhas `0..9`, colunas `0..11`).

<details>
<summary><strong>Visualização em ASCII e definição da matriz em C</strong></summary>

```text
     0 1 2 3 4 5 6 7 8 9 10 11
  0  . . . . # . . . . .  .  .
  1  . # # . # . # # # #  .  .
  2  . # . . . . . . . #  .  .
  3  . # . # # # # # . #  .  .
  4  . . . # . . . # . .  .  .
  5  # # . # . # . # # #  #  .
  6  . . . . . # . . . .  #  .
  7  . # # # # # # # # .  #  .
  8  . . . . . . . . . .  .  .
  9  . . # # # . . # # #  .  .
```

```c
// Mapa Oficial 10x12 (0 = Livre, 1 = Obstáculo)
int mapa[10][12] = {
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
```

</details>

---

## Especificação de Entrada, Saída e Estruturas

### Estrutura de Dados Sugerida

```c
typedef struct {
    int r, c;          // Coordenadas da célula no grid
    int g;             // Custo real acumulado desde a origem A
    int h;             // Heurística de Manhattan até o destino B
    int f;             // Função de avaliação: f = g + h
    int pai_r, pai_c;  // Coordenadas da célula anterior no caminho
    int aberta;        // 1 se está na Lista Aberta, 0 caso contrário
    int fechada;       // 1 se já foi expandida (Lista Fechada), 0 caso contrário
} Celula;
```

### Entrada

Leitura via teclado (`stdin`) ou arquivo de texto das coordenadas de origem `(rA, cA)` e destino `(rB, cB)`:

```text
rA cA
rB cB
```

### Saídas Obrigatórias no Terminal

1. **Status da Busca:** informar se um caminho válido foi encontrado, se o destino é inalcançável (cercado por obstáculos) ou se a origem/destino é inválida.
2. **Métricas de Desempenho:** custo total do caminho mínimo (em passos) e quantidade de células fechadas (expandidas) até atingir $B$.
3. **Rota e Comandos do Robô:** sequência de coordenadas de $A$ até $B$ e plano de navegação com movimentos ortogonais (`CIMA`, `BAIXO`, `ESQUERDA`, `DIREITA`) e sinalização de curvas de 90°.
4. **Mapa Visual em ASCII:** exibição do grid completo utilizando a legenda:

| Símbolo | Significado |
|:---:|---|
| `A` | Origem |
| `B` | Destino |
| `#` | Obstáculo (`1`) |
| `.` | Célula livre (`0`) |
| `*` | Caminho encontrado |

**Exemplo ilustrativo de saída:**

```text
Caminho encontrado! Custo total: 19 passos | Nos fechados (A*): 24
Rota: (0,0) -> (0,1) -> (0,2) -> (0,3) -> (1,3) -> (2,3) -> (2,4) -> ... -> (4,5)
Plano de Navegacao: DIREITA (3x) -> [CURVA 90] -> BAIXO (2x) -> [CURVA 90] -> DIREITA (2x) ...
```

---

## Casos de Teste Obrigatórios

Os testes abaixo devem ser executados sobre o **Mapa Oficial 10 × 12**, registrando a saída visual em ASCII, a rota completa, o custo total e a quantidade de nós fechados em ambos os sentidos:

| Cenário | Descrição | Sentido | Origem $A$ | Destino $B$ |
|---|---|---|---:|---:|
| **Teste 1** | Caminho com contorno | Ida ($A \to B$) | `(0, 0)` | `(4, 5)` |
| **Teste 1** | Caminho com contorno | Volta ($B \to A$) | `(4, 5)` | `(0, 0)` |
| **Teste 2** | Travessia longa | Ida ($A \to B$) | `(0, 0)` | `(9, 11)` |
| **Teste 2** | Travessia longa | Volta ($B \to A$) | `(9, 11)` | `(0, 0)` |

---

## Estrutura do Projeto e Compilação

O código-fonte está organizado de forma modular, separando o núcleo do algoritmo A\*, a camada de exibição no terminal e o ponto de entrada:

```text
.
├── README.md
├── LICENSE
├── main.c                 # Orquestracao dos 4 cenarios obrigatorios e leitura via stdin
├── include/
│   ├── astar.h            # Interface publica e estruturas do algoritmo A*
│   ├── exportador.h       # Interface de exportacao do historico para o visualizador web
│   └── relatorio.h        # Interface de exibicao de relatorios e mapa ASCII
├── libs/
│   ├── astar.c            # Validacao, grade, heuristica, selecao, expansao e reconstrucao
│   ├── exportador.c       # Serializacao de metricas, rotas e passos para web/dados_astar.js
│   └── relatorio.c        # Rota, plano de navegacao (curvas 90°) e mapa ASCII
├── web/
│   ├── visualizador.html  # Interface grafica interativa offline (passo a passo + graficos)
│   └── dados_astar.js     # Dados gerados automaticamente ao executar o programa em C
└── *.pdf                  # Especificacao, slides e guia visual
```

### Compilação com GCC

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude main.c libs/astar.c libs/relatorio.c libs/exportador.c -o planejador-astar
```

### Visualizador Gráfico Interativo (Extra)

Ao executar o binário a partir da raiz do projeto, o arquivo `web/dados_astar.js` é atualizado automaticamente com todos os passos da busca. Para acompanhar visualmente (Lista Aberta, Lista Fechada, valores `g/h/f` e gráfico comparativo), basta abrir [web/visualizador.html](web/visualizador.html) diretamente no navegador.

> Caso utilize funções de `<math.h>` em variações com distância euclidiana, adicione a flag `-lm` no Linux/macOS.

### Execução

```bash
# Linux / macOS
./planejador-astar
```

```powershell
# Windows (PowerShell)
.\planejador-astar.exe
```

---

## Requisitos de Entrega Acadêmica

Conforme a especificação formal do trabalho (individual ou em dupla), a entrega final deve ser consolidada em **um único arquivo PDF** contendo:

1. **Identificação:** nome completo dos integrantes e turma no cabeçalho.
2. **Código-fonte em C comentado:** cabeçalho de documentação (propósito, compilação e uso), comentários estruturados por função (responsabilidade, parâmetros, retorno e lógica do A*) e `main()` configurada com os cenários de teste.
3. **Relatório de Execução:** prints/saídas de terminal dos 4 cenários obrigatórios (Teste 1 e Teste 2, ida e volta).

---

## Tecnologias e Conceitos

- **Linguagem C (C11)**
- **Teoria dos Grafos:** representação implícita em matriz bidimensional
- **Algoritmo A\* (A-Estrela):** listas aberta e fechada, relaxamento e encadeamento de predecessores
- **Heurística de Manhattan:** admissibilidade e otimalidade em malhas ortogonais

---

## Materiais de Apoio

- [Especificação completa do trabalho](<./Trabalho Computacional_ Planejador de Caminhos em Grid com Algoritmo A_ em C.pdf>)
- [Slides Aula 2 — O Algoritmo A* (A-Estrela)](<./Slides Aula 2_ O Algoritmo A_ (A-Estrela) - Matemática Discreta.pdf>)
- [Guia Visual — Exemplo das Cidades e Navegação em Grid](<./Guia Visual_ Algoritmo A_ (A-Estrela) — Exemplo das Cidades.pdf>)

> [!TIP]
> Os slides da Aula 2 também apresentam a variação do A* com distância euclidiana em grafos espaciais ponderados (exemplo das cidades e exercício comparativo com fator $\alpha > 1$), útil para aprofundamento teórico sobre admissibilidade.

---

## Contexto Acadêmico

- **Instituição:** Instituto Federal do Espírito Santo (IFES) — Campus Colatina
- **Curso:** Bacharelado em Sistemas de Informação
- **Disciplina:** Matemática Discreta (Teoria dos Grafos)
- **Professor:** Eduardo Max Amaro Amaral

---

## Licença

Este projeto está licenciado sob a **GNU General Public License v3.0**. Consulte o arquivo [LICENSE](LICENSE) para mais detalhes.
