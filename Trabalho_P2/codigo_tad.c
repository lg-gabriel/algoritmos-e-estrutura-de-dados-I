#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

/* --- Funcoes auxiliares de entrada --- */

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
static void encerrarPorFimDeEntrada(void) {
    printf("\nEntrada encerrada. Finalizando o programa.\n");
    exit(EXIT_FAILURE);
}

void lerString(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) == NULL) {
        encerrarPorFimDeEntrada();
    }

    char *quebra = strchr(destino, '\n');
    if (quebra != NULL) {
        *quebra = '\0';
    } else if (!feof(stdin)) {
        limparBuffer(); /* nome maior que o campo: descarta o excesso */
    }
}

static int lerInteiro(const char *mensagem, int min, int max) {
    char buffer[128];
    char *fim;
    long valor;
    for (;;) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            encerrarPorFimDeEntrada();
        }

        /* Linha maior que o buffer: descarta o resto para nao contaminar a proxima leitura. */
        if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
            limparBuffer();
            printf("Entrada invalida! Digite apenas numeros inteiros.\n");
            continue;
        }

        valor = strtol(buffer, &fim, 10);
        /* Aceita apenas se houve conversao e o valor esta no intervalo. */
        if (fim == buffer || (*fim != '\n' && *fim != '\0')) {
            printf("Entrada invalida! Digite apenas numeros inteiros.\n");
            continue;
        }
        
        if (valor < min || valor > max) {
            printf("Valor fora do intervalo [%d, %d]. Tente novamente.\n", min, max);
            continue;
        }
        return (int)valor;
    }
}

/* --- Operacoes da Estrutura de Dados --- */

No* buscarNoPorCamisa(No *lista, int camisa) {
    No *atual = lista;
    while (atual != NULL) {
        if (atual->dados.camisa == camisa) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

void inserirOrdenado(No **lista, Jogador novoJogador) {
    No *novoNo = (No *)malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    novoNo->dados = novoJogador;
    novoNo->proximo = NULL;

    if (*lista == NULL || novoJogador.camisa < (*lista)->dados.camisa) {
        novoNo->proximo = *lista;
        *lista = novoNo;
        return;
    }

    No *atual = *lista;
    while (atual->proximo != NULL && atual->proximo->dados.camisa < novoJogador.camisa) {
        atual = atual->proximo;
    }

    novoNo->proximo = atual->proximo;
    atual->proximo = novoNo;
}

/* --- Funcionalidades implementadas --- */

void exibirJogador(Jogador j) {
    printf("\n---------------------------------------\n");
    printf("Camisa: %d | Nome: %s\n", j.camisa, j.nome);
    printf("Idade: %d anos | Posicao: %s\n", j.idade, j.posicao);
    printf("Gols: %d | Assistencias: %d | Participacoes em gols: %d\n",
           j.gols, j.assistencias, j.participacoes);
}

void cadastrarJogador(No **lista) {
    Jogador novo;

    novo.camisa = lerInteiro("Digite o numero da camisa: ", 1, 99);

    if (buscarNoPorCamisa(*lista, novo.camisa) != NULL) {
        printf("Erro! Ja existe um jogador com esse numero de camisa.\n");
        return;
    }

    printf("Digite o nome do jogador: ");
    lerString(novo.nome, sizeof(novo.nome));

    novo.idade = lerInteiro("Digite a idade do jogador: ", 10, 100);

    int opcaoPosicao;
    opcaoPosicao = lerInteiro("Selecione a posicao do jogador (1-ATA, 2-MEI, 3-DEF, 4-GL): ", 1, 4);

    switch (opcaoPosicao) {
        case 1:
            strcpy(novo.posicao, "ATA");
            break;
        case 2:
            strcpy(novo.posicao, "MEI");
            break;
        case 3:
            strcpy(novo.posicao, "DEF");
            break;
        case 4:
            strcpy(novo.posicao, "GL");
            break;
    }

    novo.gols = lerInteiro("Digite a quantidade de gols: ", 0, 9999);
    novo.assistencias = lerInteiro("Digite a quantidade de assistencias: ", 0, 9999);

    novo.participacoes = novo.gols + novo.assistencias;

    inserirOrdenado(lista, novo);
    printf("Jogador cadastrado com sucesso!\n");
}

void mostrarJogadores(No *lista) {
    if (lista == NULL) {
        printf("Nenhum jogador cadastrado!\n");
        return;
    }

    int opcaoPosicao = lerInteiro("Selecione a posicao que deseja visualizar (1-ATA, 2-MEI, 3-DEF, 4-GL, 5-Todos): ", 1, 5);
    char filtro[30];

    switch (opcaoPosicao) {
        case 1: strcpy(filtro, "ATA"); break;
        case 2: strcpy(filtro, "MEI"); break;
        case 3: strcpy(filtro, "DEF"); break;
        case 4: strcpy(filtro, "GL"); break;
        case 5: filtro[0] = '\0'; break;
        default:
            printf("Opcao invalida!\n");
            return;
    }

    int encontrados = 0;
    No *atual = lista;
    while (atual != NULL) {
        if (filtro[0] == '\0' || strcmp(atual->dados.posicao, filtro) == 0) {
            exibirJogador(atual->dados);
            encontrados++;
        }
        atual = atual->proximo;
    }

    if (encontrados == 0) {
        printf("Nenhum jogador cadastrado nessa posicao.\n");
    }
}

/* --- BUSCAR JOGADOR --- */

void buscarJogador(No *lista) {

    if (lista == NULL) {
        printf("Nenhum jogador cadastrado!\n");
        return;
    }

    int numero;

    numero = lerInteiro("Digite o numero da camisa do jogador: ", 1, 99);

    No *encontrado = buscarNoPorCamisa(lista, numero);

    if (encontrado == NULL) {
        printf("Jogador nao encontrado!\n");
    } else {
        printf("\nJogador encontrado!");
        exibirJogador(encontrado->dados);
    }
}

/* --- REMOVER JOGADOR --- */

void removerJogador(No **lista) {

    if (*lista == NULL) {
        printf("Nenhum jogador cadastrado!\n");
        return;
    }

    int numero;

    numero = lerInteiro(
        "Digite o numero da camisa do jogador que deseja remover: ", 1, 99
    );

    No *atual = *lista;
    No *anterior = NULL;

    while (atual != NULL && atual->dados.camisa != numero) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Jogador nao encontrado!\n");
        return;
    }

    if (anterior == NULL) {
        *lista = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);

    printf("Jogador removido com sucesso!\n");
}

void alterarJogador(No **lista) {
    if (*lista == NULL) {
        printf("Nenhum jogador cadastrado!\n");
        return;
    }

    printf("\nCamisas cadastradas: ");
    for (No *p = *lista; p != NULL; p = p->proximo) {
        printf("[%d] ", p->dados.camisa);
    }
    printf("\n");

    int camisaAtual = lerInteiro(
        "Digite o numero da camisa do jogador que deseja alterar: ", 1, 99
    );

    No *alvo = buscarNoPorCamisa(*lista, camisaAtual);
    if (alvo == NULL) {
        printf("Jogador nao encontrado!\n");
        return;
    }

    int opcaoCampo;
    do {
        printf("\nDados atuais do jogador:");
        exibirJogador(alvo->dados);

        printf("\nQual informacao deseja alterar?\n");
        printf("1 - Numero da camisa\n");
        printf("2 - Nome\n");
        printf("3 - Idade\n");
        printf("4 - Posicao\n");
        printf("5 - Quantidade de gols\n");
        printf("6 - Quantidade de assistencias\n");
        printf("0 - Concluir alteracoes\n");
        opcaoCampo = lerInteiro("Escolha: ", 0, 6);

        switch (opcaoCampo) {
            case 1: {
                int novaCamisa = lerInteiro("Digite o novo numero da camisa: ", 1, 99);
                if (novaCamisa == alvo->dados.camisa) {
                    printf("O jogador ja possui esse numero de camisa.\n");
                } else if (buscarNoPorCamisa(*lista, novaCamisa) != NULL) {
                    printf("Erro! Esse numero de camisa ja pertence a outro jogador.\n");
                } else {
                    Jogador atualizado = alvo->dados;
                    atualizado.camisa = novaCamisa;

                    /* Remove o no atual (mesma logica de removerJogador); ele sempre existe,
                       pois alvo foi encontrado na lista acima. */
                    No *atual = *lista;
                    No *anterior = NULL;

                    while (atual != NULL && atual->dados.camisa != alvo->dados.camisa) {
                        anterior = atual;
                        atual = atual->proximo;
                    }

                    if (anterior == NULL) {
                        *lista = atual->proximo;
                    } else {
                        anterior->proximo = atual->proximo;
                    }

                    free(atual);

                    inserirOrdenado(lista, atualizado);
                    alvo = buscarNoPorCamisa(*lista, novaCamisa);
                    printf("Numero da camisa alterado com sucesso!\n");
                }
                break;
            }

            case 2:
                printf("Digite o novo nome do jogador: ");
                lerString(alvo->dados.nome, sizeof(alvo->dados.nome));
                printf("Nome alterado com sucesso!\n");
                break;

            case 3:
                alvo->dados.idade = lerInteiro("Digite a nova idade do jogador: ", 10, 100);
                printf("Idade alterada com sucesso!\n");
                break;

            case 4: {
                int opcaoPosicao = lerInteiro(
                    "Selecione a posicao do jogador (1-ATA, 2-MEI, 3-DEF, 4-GL): ", 1, 4
                );

                switch (opcaoPosicao) {
                    case 1: strcpy(alvo->dados.posicao, "ATA"); break;
                    case 2: strcpy(alvo->dados.posicao, "MEI"); break;
                    case 3: strcpy(alvo->dados.posicao, "DEF"); break;
                    case 4: strcpy(alvo->dados.posicao, "GL");  break;
                }
                printf("Posicao alterada com sucesso!\n");
                break;
            }

            case 5:
                alvo->dados.gols = lerInteiro("Digite a nova quantidade de gols: ", 0, 9999);
                alvo->dados.participacoes = alvo->dados.gols + alvo->dados.assistencias;
                printf("Quantidade de gols alterada com sucesso!\n");
                break;

            case 6:
                alvo->dados.assistencias = lerInteiro("Digite a nova quantidade de assistencias: ", 0, 9999);
                alvo->dados.participacoes = alvo->dados.gols + alvo->dados.assistencias;
                printf("Quantidade de assistencias alterada com sucesso!\n");
                break;

            case 0:
                printf("Alteracoes concluidas!\n");
                break;
        }
    } while (opcaoCampo != 0);
}

void mostrarArtilheiro(No *lista) {
    if (lista == NULL) {
        printf("Nenhum jogador cadastrado!\n");
        return;
    }

    // 1. Conta quantos jogadores existem na lista
    int total = 0;
    for (No *atual = lista; atual != NULL; atual = atual->proximo) {
        total++;
    }

    // 2. Cria um vetor auxiliar de ponteiros para nao alterar a ordem original da lista
    No **ranking = (No **)malloc(total * sizeof(No *));
    if (ranking == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    int idx = 0;
    for (No *atual = lista; atual != NULL; atual = atual->proximo) {
        ranking[idx++] = atual;
    }

    // 3. Ordena o vetor por gols (decrescente) e desempata por participacoes (decrescente)
    for (int i = 0; i < total - 1; i++) {
        int melhor = i;
        for (int j = i + 1; j < total; j++) {
            int maisGols = ranking[j]->dados.gols > ranking[melhor]->dados.gols;
            int empateGolsMaisPart =
                (ranking[j]->dados.gols == ranking[melhor]->dados.gols) &&
                (ranking[j]->dados.participacoes > ranking[melhor]->dados.participacoes);

            if (maisGols || empateGolsMaisPart) {
                melhor = j;
            }
        }
        if (melhor != i) {
            No *temp = ranking[i];
            ranking[i] = ranking[melhor];
            ranking[melhor] = temp;
        }
    }

    // 4. Exibe o Top 5 (ou todos, se houver menos de 5 cadastrados)
    int limite = (total < 5) ? total : 5;

    printf("\n========================================\n");
    printf("       TOP %d - ARTILHARIA DO TIME       \n", limite);
    printf("========================================\n");
    for (int i = 0; i < limite; i++) {
        Jogador j = ranking[i]->dados;
        printf("%do - %s (Camisa %d | %s) -> %d gols | %d assist. | %d participacoes\n",
               i + 1, j.nome, j.camisa, j.posicao, j.gols, j.assistencias, j.participacoes);
    }

    free(ranking);
}

void liberarLista(No **lista) {
    No *atual = *lista;
    while (atual != NULL) {
        No *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    *lista = NULL;
}

/* --- Menu Principal --- */

int main() {
    No *listaJogadores = NULL;
    int opcao;

    do {
        printf("\n========================================\n");
        printf("        REGISTRO DE JOGADORES           \n");
        printf("========================================\n");
        printf("1 - Adicionar um jogador\n");
        printf("2 - Mostrar jogadores cadastrados\n");
        printf("3 - Buscar um jogador\n");
        printf("4 - Remover um jogador\n");
        printf("5 - Alterar informacoes de um jogador\n");
        printf("6 - Ver ranque de artilharia do time\n");
        printf("0 - Sair\n");
        opcao = lerInteiro("Escolha: ", 0, 6);

        switch (opcao) {
            case 1:
                cadastrarJogador(&listaJogadores);
                break;
            case 2:
                mostrarJogadores(listaJogadores);
                break;
            case 3:
                buscarJogador(listaJogadores);
                break;
            case 4:
                removerJogador(&listaJogadores);
                break;
            case 5:
                alterarJogador(&listaJogadores);
                break;
            case 6:
                mostrarArtilheiro(listaJogadores);
                break;
            case 0:
                liberarLista(&listaJogadores);
                printf("Memoria liberada. Encerrando o sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
