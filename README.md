# O Cubo Eleitoral - PDS-I (TP 2026/2)

Sistema de apuracao de votos para presidente, em C, para o terminal.
Os dados ficam em `votos[estado][candidato][zona]`; os totais e percentuais
sao sempre calculados percorrendo o cubo (nao ha colunas de totais guardadas).

## Arquivos

| Arquivo      | Conteudo                                              |
|--------------|-------------------------------------------------------|
| `main.c`     | Menu e programa principal                             |
| `eleicao.h`  | Constantes, estrutura `Eleicao` e prototipos          |
| `eleicao.c`  | Cadastros, lancamentos, calculos e relatorios         |

## Como compilar

No terminal, dentro da pasta do projeto:

```
gcc -std=c99 -Wall -Wextra -o cubo_eleitoral main.c eleicao.c
```

Para executar:

```
./cubo_eleitoral
```

Usa apenas a biblioteca padrao do C (sem `-lm`, sem bibliotecas extras),
entao compila da mesma forma em Raspberry Pi (ARM) e em PCs comuns.

## Testando com os dados do enunciado

As constantes oficiais sao 27 estados, 5 candidatos e 20 zonas. Para
reproduzir o exemplo do enunciado (2 estados, 3 candidatos, 4 zonas),
compile uma versao de teste sem editar o codigo:

```
gcc -std=c99 -Wall -Wextra -o cubo_teste -DNUM_ESTADOS=2 -DNUM_CANDIDATOS=3 -DNUM_ZONAS=4 main.c eleicao.c
```

Com ela, lance os votos do exemplo e confira: 85 votos em Minas Gerais,
36 em Sao Paulo, 121 no total, apuracao 4/4, 2/4 e 6/8 (75%).

## Decisoes de implementacao

- Entradas lidas com `fgets` (linha inteira); Enter vazio no primeiro campo
  pede confirmacao (S/N), e campos posteriores vazios descartam o registro.
- Numeros eleitorais repetidos sao recusados (desafio opcional implementado).
- A opcao 5 so funciona com todos os estados e candidatos cadastrados; depois
  do primeiro lancamento valido, as opcoes 1 e 2 ficam bloqueadas.
- Um novo lancamento na mesma celula substitui o valor anterior.
- Voto `-1` = pendente (nao entra na soma); `0` = zero voto informado.
- Segundo turno: so definido com 100% das zonas completas; vencedor se
  `votos >= total / 2 + 1` (divisao inteira). Empate na lideranca e informado.
- Percentuais usam virgula decimal, como no enunciado. Sem votos, sao 0,00%
  (nao ha divisao por zero).
- Mensagens sem acento para evitar problemas de codificacao no terminal.
