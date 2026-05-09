# Sistema Universal de Paciencias

Projeto de Laboratorios de Informatica II / Programacao II.

## Estrutura

| Modulo            | Responsabilidade                                       |
|-------------------|--------------------------------------------------------|
| `carta`           | Tipo `Carta`, `Valor`, `Naipe` e operacoes basicas     |
| `baralho`         | Conjunto de cartas; suporta `BARALHOS n` (1..4)        |
| `interface`       | Toda a apresentacao: emojis, cores, tabuleiros         |
| `jogoGolf`        | Logica e ciclo do Golf (Fase 2)                        |
| `jogoSSimon`      | Logica e ciclo do Simple Simon (Fase 2)                |
| `regras`          | Validacao de regras MOV/AUTO da DSL                    |
| `dsl`             | Parser dos ficheiros `.paciencia`                      |
| `pilha`           | `EstadoJogo`, jogadas validas, automovimentos, vitoria |
| `undo`            | Pilha de historico para a operacao `u`                 |
| `saveload`        | Gravacao e leitura no formato do enunciado             |
| `motor`           | Motor universal Fase 3 (le pasta, escolhe, ciclo)      |
| `main`            | Menu inicial (Golf / Simple Simon / DSL / sair)        |

A separacao logica/interface e estrita: nenhum modulo de logica imprime para
o terminal. O `main`, `jogoGolf`, `jogoSSimon` e `motor` sao os unicos que
chamam funcoes do `interface`.

## Compilar

```
make
```

Para verificar os limites do enunciado (complexidade <= 10, statements <= 15,
sem `goto`, `break` ou `continue`):

```
make check
```

## Executar

```
./paciencia
```

## Adicionar uma paciencia

Coloca um ficheiro `*.paciencia` na pasta `paciencias/`. O formato esta
descrito no enunciado. Sao aceites comentarios com `#` em qualquer posicao
da linha.

Estao incluidos tres exemplos:

- `golf.paciencia`
- `simplesimon.paciencia`
- `freecell.paciencia`

## Save / Load

Dentro do motor universal (Fase 3):

- `s` grava o estado actual em `save.txt`
- Para carregar, sai do jogo (`q`), volta ao menu do motor e escolhe `L`

A primeira linha do `save.txt` contem o nome do ficheiro `.paciencia`
(ex: `freecell.paciencia`); as linhas seguintes contem as cartas de cada
pilha, do fundo para o topo, no formato `<valor><naipe>` (`A`,`2`..`10`,
`J`,`Q`,`K` para o valor; `C`/`D`/`H`/`S` para o naipe).
