# Relatorio de Alteracoes

Resumo das mudancas feitas em cada ficheiro relativamente a versao
original. As alteracoes seguem tres objectivos: corrigir erros, respeitar
os requisitos do enunciado e maximizar a reutilizacao de codigo.

---

## main.c
- Adicionado `setlocale(LC_ALL, "pt_PT.UTF-8")` no inicio (estava no Golf, mas
  o motor universal tambem precisa).
- Removidos acentos em strings nao essenciais para evitar problemas de
  rendering em terminais sem UTF-8 (mantidos onde sao parte da apresentacao).

## carta.c / carta.h
- Comentarios uniformizados em portugues.
- `compararCarta` mantida com a mesma semantica, escrita mais legivel.

## baralho.c / baralho.h
- **NOVO:** `criarBaralhoMultiplo(b, n)` para suportar o comando DSL
  `BARALHOS n` (Fase 3). `criarBaralho` agora e um atalho para n=1.
- `MAX_CARTAS_TOTAL = 52 * MAX_BARALHOS` (suporta ate 4 baralhos).
- Campo `num_baralhos` adicionado a struct `Baralho`.
- `srand` agora so e chamado uma vez por execucao (variavel `static` local
  a `baralhar`), evitando seed repetida quando ha varias chamadas seguidas.

## regras.c / regras.h
- **REFACTOR:** decomposto em micro-funcoes `validarOrdemPar`,
  `validarNaipeCorPar`, `validarValorDestino`, `validarNaipeCorDestino` para
  manter complexidade <=10 e statements <=15 em todas as funcoes.
- `mesmaCor` agora delega numa funcao auxiliar `corCarta`.
- Sem alteracoes de comportamento.

## dsl.c / dsl.h
- **CORRIGIDO:** comentarios `#` no MEIO da linha agora sao removidos
  correctamente (`removerComentario`). A versao anterior so ignorava linhas
  que comecavam por `#`, o que viola o enunciado.
- `linhaTemConteudo` separada para nao usar `continue`.
- `lerComandoSimples`, `lerComandoTipo`, `lerComandoInitWin`,
  `lerComandoMovAuto` reorganizadas (renomeei `analisarVisibilidade` ->
  `analisarFlagTipo` por clareza).
- `processarFlagsMovimento` foi MOVIDA do `motor.c` para o `dsl.c` (e o seu
  lugar logico, e elimina dependencia circular).
- `lerPaciencia` agora inicializa `num_baralhos = 1` por defeito, evitando
  comportamento indefinido se o ficheiro omitir `BARALHOS`.

## pilha.c / pilha.h
- **REFACTOR profundo** em micro-funcoes:
  - `configurarPilha`, `encherPilhaInicial` (criacao)
  - `construirSequencia`, `validacoesBasicas` (validacao)
  - `tentarAutoComCartas`, `tentarRegraEntreDuas`, `aplicarUmaRegraAuto`,
    `correrTodasRegrasAuto` (auto-movimentos)
- `encontrarTipo` foi promovida para `encontrarIndiceTipo` publica, para o
  `saveload.c` poder reutiliza-la sem duplicar codigo.
- `aplicarVisibilidade` exposta como `aplicarVisibilidadePilha` para
  reutilizacao no carregamento de jogos.
- `MAX_CARTAS_PILHA = 208` (suporta multiplos baralhos sem overflow).
- `verificarVitoriaEstado` agora reutiliza `numCartasTipo` em vez de
  duplicar o ciclo de contagem.

## undo.c / undo.h
- Apenas comentarios uniformizados. Logica intacta (era simples e correcta).

## saveload.c / saveload.h
- **CORRIGIDO:** bug do `naipeChar` nao inicializado se nenhum match desse
  (potencial uso de variavel indefinida). Reescrito com `naipeParaChar`
  retornando `?` no caso default.
- **CORRIGIDO:** primeira linha do save passa a ter `<nome>.paciencia` em
  vez de so `<nome>` (o enunciado exige o nome do ficheiro).
- **IMPLEMENTADO:** `carregarJogo` -- estava praticamente vazio na versao
  original. Le primeira linha (nome), aloca `EstadoJogo`, le cada pilha
  linha a linha usando `parseCarta` e `preencherPilhaDeLinha`.
- Adicionadas `valorParaTexto`, `textoParaValor`, `charParaNaipe`,
  `parseCarta` e `chomp` como auxiliares limpos.
- Assinatura de `carregarJogo` modificada: agora devolve `EstadoJogo*`
  directamente (mais util para o motor) e escreve o nome da paciencia num
  buffer fornecido pelo chamador.

## interface.c / interface.h
- **CONSOLIDADO:** todas as cores ANSI passam por funcoes nomeadas
  (`corVermelha`, `corPreta`, `resetCor`).
- Tabela de emojis renomeada para `CARTA_EMOJI` (mais clara).
- `imprimirLinhaGolf` extraida para nao misturar layout com logica.
- `interface.h` deixa de incluir `jogoGolf.h` e `jogoSSimon.h` para evitar
  dependencias circulares; protótipos de `mostrarJogo` /
  `mostrarTabuleiroSSimon` movidos para o header do jogo respectivo.
- `linha` renomeada para `linhaSSimon` (melhor expressa o que faz).
- `calculaALturaMaxColuna` -> `calculaAlturaMaxColuna` (typo corrigido).
- `fraseFimJogo` mantida e melhorada.

## jogoGolf.c / jogoGolf.h
- **REFACTOR:** `processaJogada` reduzida partindo em `comprarCarta` e
  `tentarJogarColuna`.
- `encontrarTopoVisivel` extraida (reutilizada em `fazerJogada` e
  `verificaSeHaJogadas` -- elimina duplicacao).
- `colunaTemJogada` extraida (mesma logica num so sitio).
- `turnoGolf` extraida do ciclo principal para reduzir complexidade da
  funcao `jogoGolf`.
- `processaJogada` ja nao gera mensagem de erro para a opcao 9 (sair),
  que e um valor valido.

## jogoSSimon.c / jogoSSimon.h
- **REFACTOR:** `processarJogadaSSimon` (que estava no limite) partida em
  `colunasValidas` + corpo principal limpo.
- `colunaTemSequenciaCompleta` e `proximaFundacaoLivre` extraidas.
- `cartaVazia` factorizada (era o mesmo padrao em varios sitios).
- `turnoSSimon` extraida para o ciclo principal ficar legivel.
- A frase "Parabens! Venceste o jogo!" passou a ser dada apenas pelo
  `fraseFimJogo` no fim, evitando duplicacao.

## motor.c / motor.h (RECONSTRUIDO)
A versao original tinha duas funcoes com o mesmo nome
(`imprimirTabuleiroUniversal`) -- nao compilava -- e a funcao publica
`iniciarMotorUniversal` nem sequer existia.

- **NOVO:** `iniciarMotorUniversal` -- ponto de entrada da Fase 3.
- **NOVO:** `listarPaciencias`, `terminaPaciencia` -- le todos os ficheiros
  `.paciencia` da pasta `paciencias/`.
- **NOVO:** `escolherPaciencia` -- menu numerado.
- **NOVO:** `jogarPaciencia` -- abre o ficheiro, cria baralho com o numero
  correcto de baralhos, cria estado, corre o ciclo, liberta tudo.
- **NOVO:** `carregarEJogar` -- le a paciencia da 1.a linha do save, le o
  estado, retoma o jogo.
- `executarSessao` aloca o `Historico` no HEAP (era o bug da versao
  original quando uniamos tudo: 12 MB de stack causavam segfault).
- `imprimirTabuleiroUniversal` final reutiliza `mostrarCarta` da interface
  (reutilizacao pedida).
- Funcoes pequenas de menu: `opcaoJogar`, `menuMotor`, `processarComando`,
  `realizarMovimento`, `tratarSave`, `tratarLoad`, `turnoMotor`. Tudo abaixo
  dos limites.

---

## Resumo de validacao

| Requisito                              | Estado |
|----------------------------------------|--------|
| Compila sem warnings (-Wall -Wextra)   | OK     |
| Complexidade ciclomatica <= 10         | OK     |
| Statements por funcao <= 15            | OK     |
| Sem `goto`, `break`, `continue`        | OK     |
| Sem variaveis globais                  | OK     |
| Logica e interface separadas           | OK     |
| Funcoes documentadas                   | OK     |
| Suporte a multiplos baralhos           | OK     |
| Comentarios `#` inline na DSL          | OK     |
| Save no formato do enunciado           | OK     |
| Load funcional                         | OK     |
| Undo (`u`)                             | OK     |
| Listagem de paciencias da pasta        | OK     |

Validacao automatica disponivel via `make check`.

## Pendente / sugestoes

- **Testes CUnit:** o enunciado pede testes CUnit para todas as funcoes da
  logica. Nao foram incluidos nesta entrega (nao estavam na versao que
  enviaste). Sao um bom proximo passo: comecar pelos modulos mais isolados
  (`carta`, `regras`, `pilha`).
- **Avaliacao de pares e individual:** lembra-te do requisito de avaliar
  cada colega em cada etapa (caso contrario, ZERO).
