# Satélite Guará — Codificação Recursiva de Mapas

Programa em C que **comprime e reconstrói mapas de terreno** usando divisão recursiva em quadrantes (a ideia por trás de uma *quadtree*). Dado um mapa de satélite, ele gera um código compacto; dado o código, ele reconstrói o mapa original ou avisa que o código é inválido.

## Sobre

Projeto 2 da disciplina de **Algoritmos e Programação II**, na Universidade Presbiteriana Mackenzie (2º semestre de 2026), desenvolvido em dupla.

O mapa é uma grade de N linhas por M colunas, e cada posição representa um tipo de terreno:

| Símbolo no mapa | Terreno | Letra no código |
|:---:|---|:---:|
| `^` | Floresta | `F` |
| `.` | Desmatado | `D` |
| `~` | Rio | `R` |

## Como funciona

A codificação segue uma regra simples e recursiva:

1. Se **todo o pedaço** do mapa tem o mesmo terreno, ele vira uma única letra (`F`, `D` ou `R`).
2. Se o pedaço é **misto**, o código começa com `X` e é seguido pelos códigos dos quatro quadrantes, sempre nesta ordem:

```
+----+----+
| Q1 | Q2 |
+----+----+
| Q3 | Q4 |
+----+----+
```

Quando o tamanho é ímpar, a parte de cima fica com `(linhas + 1) / 2` linhas e a parte da esquerda com `(colunas + 1) / 2` colunas. Se o pedaço tem só uma linha ou uma coluna, os quadrantes que não existem são simplesmente ignorados.

A **decodificação** faz o caminho inverso, também recursivamente: lê uma letra, preenche o pedaço (se for terreno) ou subdivide (se for `X`). O código é considerado **inválido** quando:

- acaba antes de preencher todo o mapa;
- sobram caracteres depois de o mapa estar completo;
- contém letras diferentes de `F`, `D`, `R` e `X`;
- usa `X` em um pedaço de uma única célula (que não pode ser subdividido).

## Entrada e saída

O programa lê da entrada padrão.

**Modo 1 — codificar (mapa → código):**

```
1
N M
<N linhas com M caracteres cada>
```

**Modo 2 — decodificar (código → mapa):**

```
2
N M
<código>
```

Limite: mapas de até 128 × 128.

## Como compilar e executar

Requer um compilador C (por exemplo, `gcc`).

```bash
gcc -Wall -Wextra -o satelite_guara satelite_guara.c
./satelite_guara
```

Depois é só digitar a entrada, ou usar um redirecionamento:

```bash
./satelite_guara < entrada.txt
```

## Exemplos

**Codificando um mapa 4×4:**

```
$ printf '1\n4 4\n^^..\n^^..\n~~~~\n~~~~\n' | ./satelite_guara
Codigo: XFDRR
```

Cada quadrante 2×2 é uniforme (floresta, desmatado, rio, rio), então o código é o `X` seguido de quatro letras.

**Decodificando um código com subdivisões aninhadas:**

```
$ printf '2\n4 4\nXFDXRRRFR\n' | ./satelite_guara
^^..
^^..
~~~~
~^~~
```

Aqui o terceiro quadrante é misto (`XRRRF`), então foi subdividido de novo.

**Mapa com dimensões ímpares (3×5):**

```
$ printf '1\n3 5\n^^^..\n^~~..\n~~~..\n' | ./satelite_guara
Codigo: XXFFXFRRDRD
```

**Código inválido (faltam quadrantes):**

```
$ printf '2\n4 4\nXFD\n' | ./satelite_guara
Codigo invalido
```

## Estrutura do projeto

```
.
├── satelite_guara.c   # código-fonte completo
└── README.md
```

Principais funções:

- `codificar()` — gera o código de forma recursiva;
- `decodificar()` — reconstrói o mapa e valida o código;
- `pedaco_uniforme()` — verifica se um pedaço tem um único tipo de terreno;
- `ler_mapa()` / `ler_codigo()` — leitura e tratamento da entrada.

## O que eu pratiquei neste projeto

- Raciocínio recursivo e definição de casos-base;
- Divisão de problemas em subproblemas (dividir para conquistar);
- Validação rigorosa de entrada e tratamento de casos de borda (dimensões ímpares, linhas ou colunas únicas, códigos malformados);
- Organização de código em C em funções pequenas, com nomes claros.

## Autoras

- **Giullia de Abreu Carvalho** — [GitHub](https://github.com/SEU-USUARIO)
- **Raquel da Silva Paixão** — [GitHub](https://github.com/USUARIO-DA-RAQUEL)
