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

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerString(char *destino, int tamanho) {
    fgets(destino, tamanho, stdin);
    destino[strcspn(destino, "\n")] = '\0';
}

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
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBuffer();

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