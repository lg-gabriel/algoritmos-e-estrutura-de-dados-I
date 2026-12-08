# ⚽ Registro de Jogadores

Sistema de linha de comando, escrito em **C**, para cadastrar e gerenciar os jogadores de um time. Os dados ficam em uma **lista simplesmente encadeada ordenada pelo número da camisa**, mantida em memória durante a execução.

## Funcionalidades

| Opção | Funcionalidade | Descrição |
|:-----:|----------------|-----------|
| 1 | Adicionar um jogador | Cadastra um novo jogador e o insere já na posição correta da lista (ordem crescente de camisa). |
| 2 | Mostrar jogadores cadastrados | Lista todos os jogadores ou filtra por posição. |
| 3 | Buscar um jogador | Localiza um jogador pelo número da camisa. |
| 4 | Remover um jogador | Remove um jogador pelo número da camisa e libera a memória do nó. |
| 5 | Alterar informações | Edita número da camisa, nome, idade, posição, gols ou assistências de um jogador. |
| 6 | Ranque de artilharia | Exibe o Top 5 do time, ordenado por gols (desempate por participações em gols). |
| 0 | Sair | Libera toda a memória alocada e encerra o programa. |

## Dados de cada jogador

| Campo | Tipo | Regra de validação |
|-------|------|--------------------|
| Camisa | `int` | Única por jogador, entre 1 e 99 |
| Nome | `char[50]` | Até 49 caracteres (o excesso é descartado) |
| Idade | `int` | Entre 10 e 100 |
| Posição | `char[30]` | `ATA`, `MEI`, `DEF` ou `GL` |
| Gols | `int` | Entre 0 e 9999 |
| Assistências | `int` | Entre 0 e 9999 |
| Participações | `int` | Calculado automaticamente: `gols + assistências` |

### Posições disponíveis

| Código | Posição |
|:------:|---------|
| `ATA` | Atacante |
| `MEI` | Meio-campista |
| `DEF` | Defensor |
| `GL` | Goleiro |

## Como compilar e executar

**Requisitos:** um compilador C (por exemplo, `gcc`).

```bash
# Compilar (ajuste "main.c" para o nome do seu arquivo)
gcc main.c -o registro_jogadores -Wall -Wextra

# Executar
./registro_jogadores
```

No Windows (MinGW):

```bash
gcc main.c -o registro_jogadores.exe
registro_jogadores.exe
```

## Exemplo de uso

```text
========================================
        REGISTRO DE JOGADORES
========================================
1 - Adicionar um jogador
2 - Mostrar jogadores cadastrados
3 - Buscar um jogador
4 - Remover um jogador
5 - Alterar informacoes de um jogador
6 - Ver ranque de artilharia do time
0 - Sair
Escolha: 1
Digite o numero da camisa: 9
Digite o nome do jogador: Carlos Silva
Digite a idade do jogador: 24
Selecione a posicao do jogador (1-ATA, 2-MEI, 3-DEF, 4-GL): 1
Digite a quantidade de gols: 12
Digite a quantidade de assistencias: 5
Jogador cadastrado com sucesso!
```

## Estrutura do código

O programa usa duas estruturas principais:

```c
typedef struct {
    char nome[50];
    int camisa;
    int idade;
    char posicao[30];
    int gols;
    int assistencias;
    int participacoes;
} Jogador;

typedef struct No {
    Jogador dados;
    struct No *proximo;
} No;
```

### Funções principais

**Entrada de dados**

- `limparBuffer()` – descarta o restante da linha no buffer de entrada.
- `encerrarPorFimDeEntrada()` – avisa e encerra o programa quando a entrada acaba (por exemplo, com Ctrl+D).
- `lerString()` – lê o nome com `fgets`, removendo o `\n` e descartando o excesso se a linha for maior que o campo.
- `lerInteiro()` – lê e valida um inteiro dentro de um intervalo `[min, max]`, repetindo a pergunta até receber uma entrada válida. Também é usada para ler a opção do menu principal.

**Operações da lista encadeada**

- `buscarNoPorCamisa()` – retorna o nó com a camisa informada (ou `NULL`).
- `inserirOrdenado()` – insere um novo nó mantendo a lista ordenada por camisa.
- `liberarLista()` – libera todos os nós ao encerrar o programa.

**Ranking**

- `compararArtilharia()` – função de comparação usada pelo `qsort` para ordenar o ranking.

**Funcionalidades do menu**

- `cadastrarJogador()`, `mostrarJogadores()`, `buscarJogador()`, `removerJogador()`, `alterarJogador()` e `mostrarArtilheiro()`.
- `exibirJogador()` – formata e imprime os dados de um jogador.

### Detalhes de implementação

- **Lista ordenada:** a inserção percorre a lista até achar o ponto correto, então a lista permanece sempre em ordem crescente de camisa.
- **Alteração da camisa:** ao mudar o número, o nó é removido da lista (com a mesma lógica de `removerJogador()`) e reinserido com `inserirOrdenado()` para preservar a ordenação.
- **Ranking de artilharia:** é criado um vetor auxiliar de ponteiros, ordenado com `qsort` e o comparador `compararArtilharia()`, de modo que a ordem original da lista não é alterada. O critério é: mais gols; em caso de empate, mais participações em gols; persistindo o empate, menor número de camisa. Esse último critério torna o resultado sempre igual, já que o `qsort` não é estável. O vetor é liberado após a exibição.
- **Validação de entrada:** `lerInteiro()` usa `fgets` + `strtol`, rejeitando letras, valores vazios e números fora do intervalo. Linhas maiores que o buffer são descartadas por inteiro, para não contaminar a leitura seguinte.
- **Fim da entrada (EOF):** se a entrada terminar, o programa encerra de forma limpa em vez de ficar repetindo a pergunta.
- **Gerenciamento de memória:** cada nó é alocado com `malloc` e liberado com `free` na remoção ou ao sair.

### Complexidade

| Operação | Complexidade |
|----------|:------------:|
| Inserir | O(n) |
| Buscar | O(n) |
| Remover | O(n) |
| Ranking de artilharia | O(n log n) |

## Limitações conhecidas e melhorias futuras

- Os dados existem apenas em memória e são perdidos ao fechar o programa. Uma melhoria possível é salvar e carregar os jogadores de um arquivo (texto ou binário).
- O nome do jogador pode ficar vazio.
- `inserirOrdenado()` não informa ao chamador se a alocação falhou, então o cadastro mostraria sucesso mesmo nesse caso (praticamente impossível para nós tão pequenos).
