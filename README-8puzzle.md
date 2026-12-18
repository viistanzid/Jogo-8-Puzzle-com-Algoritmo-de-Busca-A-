# Jogo 8-Puzzle com Algoritmo A* (A-Estrela)

## Objetivo

Resolver automaticamente o jogo **8-Puzzle**, levando um tabuleiro 3x3 embaralhado até o estado final com o **menor custo possível**, usando o algoritmo **A\***.

## Estado final

O tabuleiro é considerado resolvido quando está na seguinte configuração, em que `0` representa o espaço vazio:

```text
1  2  3
4  5  6
7  8  0
```

## Níveis de dificuldade

O programa começa do estado final e aplica movimentos aleatórios para embaralhar o tabuleiro. Quanto maior a quantidade de movimentos, mais difícil tende a ser o jogo.

| Opção | Nível | Movimentos aleatórios |
|-------|-------|-----------------------|
| 1 | Fácil 1 | 4 |
| 2 | Fácil 2 | 8 |
| 3 | Médio 1 | 14 |
| 4 | Médio 2 | 18 |
| 5 | Difícil | 25 |
| 0 | Parar de jogar | – |

## Como o custo é calculado

O custo de cada estado é a soma de dois valores:

| Custo | Descrição |
|-------|-----------|
| **g** (custo real) | Soma dos custos dos movimentos feitos até o estado atual. Mover uma peça custa o **valor dessa peça** (mover o 5 custa 5, por exemplo) |
| **h** (heurística) | Para cada peça, a **distância de Manhattan** até sua posição correta, multiplicada pelo valor da peça. O resultado é a soma de todas as peças |
| **f** (custo total) | `f = g + h` |

## Como a busca funciona

1. O estado inicial, já embaralhado, entra na lista de **abertos** com seu custo calculado.
2. A lista de abertos é mantida **ordenada pelo custo total (f)**, então o estado mais promissor é sempre o primeiro.
3. O programa remove o primeiro estado da lista e o exibe na tela.
4. Se esse estado for igual ao estado final, a busca termina.
5. Caso contrário, o estado vai para a lista de **fechados** e são gerados seus vizinhos, movendo o espaço vazio para cima, para baixo, para a esquerda ou para a direita, quando o movimento é válido.
6. Cada vizinho gerado é descartado se já existir na lista de fechados com custo total menor ou igual. Os demais entram na lista de abertos.
7. O processo se repete até encontrar o objetivo.

## Estruturas utilizadas

- **`estado`**: guarda o tabuleiro, a posição do espaço vazio e os custos `g`, `h` e `f`.
- **Lista encadeada com inserção ordenada**, usada como fila de prioridade para os estados abertos e também para os fechados.
- **Funções principais**:
  - `calculoHeuristica`: calcula a heurística de um estado.
  - `Movimentar` e `novoEstado`: geram os estados vizinhos.
  - `verificarEstado`: evita reexplorar estados já visitados.
  - `sorteio`: embaralha o tabuleiro com movimentos válidos aleatórios.

## Saída

A cada estado visitado o programa mostra o tabuleiro e os custos (real, heurística e total). Quando encontra o objetivo, exibe:

- a mensagem de objetivo encontrado;
- a quantidade de **estados visitados**;
- o **tempo de execução** em milissegundos.

## Limitações

- O programa mostra os estados na ordem em que são visitados, mas não exibe o caminho final com os movimentos da solução.
- Como os movimentos aleatórios do embaralhamento podem se desfazer, o nível de dificuldade é uma tendência, e não uma garantia da distância até a solução.
