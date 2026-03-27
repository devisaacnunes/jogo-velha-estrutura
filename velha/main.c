/* main.c - arquivo principal com interface do jogo */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "game_graph.h"
#include "bot.h"
#include "colors.h"

/* compatibilidade entre windows e unix/linux */
#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN() system("cls")
    #define SLEEP(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define CLEAR_SCREEN() system("clear")
    #define SLEEP(ms) usleep(ms * 1000)
#endif

/* limpa a tela do console */
void clear_screen() {
    CLEAR_SCREEN();
}

/* imprime o cabeçalho do jogo */
void print_header() {
    printf(COLOR_TITLE "====================================\n");
    printf("           JOGO DA VELHA          \n");
    printf("====================================\n" RESET);
}

/* imprime o tabuleiro atual com cores e coordenadas */
void print_tab(char *b) {
    printf("\n");
    printf(COLOR_BOARD "    0   1   2\n");  // coordenadas das colunas
    printf("   +---+---+---+\n");
    
    for (int row = 0; row < 3; row++) {
        printf("%d  |", row);  // coordenada da linha
        for (int col = 0; col < 3; col++) {
            int idx = row * 3 + col;
            char c = b[idx];
            
            if (c == 'X') {
                printf(COLOR_X " %c " COLOR_BOARD, c);  // X em azul
            } else if (c == 'O') {
                printf(COLOR_O " %c " COLOR_BOARD, c);  // O em vermelho
            } else {
                printf("   ");  // posição vazia
            }
            printf("|");
        }
        printf("\n");
        
        if (row < 2) {
            printf("   +---+---+---+\n");
        }
    }
    printf("   +---+---+---+\n" RESET);
}

/* mostra o status atual do jogo e quem é a vez */
void print_status(Estado *e, char turno) {
    printf("\n" COLOR_MSG "=== STATUS ======================\n" RESET);
    
    if (e->status == 0) {  // jogo em andamento
        printf("Partida em andamento\n");
        printf("Vez do jogador: ");
        if (turno == 'X') {
            printf(COLOR_X "X" RESET);
        } else {
            printf(COLOR_O "O" RESET);
        }
        printf("\n");
    } else if (e->status == 1) {
        printf(COLOR_X ">>> X VENCEU! <<<\n" RESET);
    } else if (e->status == 2) {
        printf(COLOR_O ">>> O VENCEU! <<<\n" RESET);
    } else {
        printf(">>> EMPATE! <<<\n");
    }
    printf("\n");
}

/* processa a jogada de um jogador humano */
void jogada_humana(Vertex **v, char jogador) {
    int p;
    Estado *e = (Estado *)(*v)->value;
    char novo[10];
    char input[10];

    while (1) {
        printf("Jogador ");
        if (jogador == 'X') {
            printf(COLOR_X "X" RESET);
        } else {
            printf(COLOR_O "O" RESET);
        }
        printf(" - escolha uma posicao (0-8) ou linha,coluna (ex: 1,2): ");
        
        fgets(input, sizeof(input), stdin);
        
        // tenta ler como coordenadas linha,coluna
        int row, col;
        if (sscanf(input, "%d,%d", &row, &col) == 2) {
            if (row >= 0 && row <= 2 && col >= 0 && col <= 2) {
                p = row * 3 + col;  // converte para índice linear
            } else {
                printf(COLOR_MSG "Coordenadas invalidas! Use numeros entre 0 e 2.\n" RESET);
                continue;
            }
        } else {
            // tenta ler como número direto
            if (sscanf(input, "%d", &p) != 1) {
                printf(COLOR_MSG "Entrada invalida!\n" RESET);
                continue;
            }
        }
        
        if (p < 0 || p > 8) {
            printf(COLOR_MSG "Posicao invalida! Use numeros de 0 a 8.\n" RESET);
            continue;
        }
        
        if (e->board[p] != '_') {
            printf(COLOR_MSG "Posicao ja ocupada! Escolha outra.\n" RESET);
            continue;
        }

        strcpy(novo, e->board);
        novo[p] = jogador;  // faz a jogada no tabuleiro

        // busca nos estados adjacentes (jogadas possíveis)
        Edge *ed = (*v)->first;
        while (ed) {
            Estado *d = (Estado *) ed->head->value;
            if (strcmp(d->board, novo) == 0) {
                *v = ed->head;  // move para o novo estado
                
                // animação da jogada
                clear_screen();
                print_header();
                Estado *novo_e = (Estado *)(*v)->value;
                print_tab(novo_e->board);
                printf(COLOR_MSG "\nJogada realizada na posicao %d!\n" RESET, p);
                
                SLEEP(800);
                
                return;
            }
            ed = ed->next;
        }

        printf(COLOR_MSG "Jogada invalida!\n" RESET);
    }
}

/* mostra o menu principal com opções de jogo */
void print_menu() {
    clear_screen();
    print_header();
    
    printf("\n" "\033[1;33m" "===============================\n");
    printf("          MENU PRINCIPAL         \n");
    printf("===============================\n");
    printf(COLOR_X "1. Jogador X" "\033[1;33m" " vs " COLOR_O "Jogador O\n");
    printf(COLOR_X "2. Jogador X" "\033[1;33m" " vs " COLOR_O "Bot O\n");
    printf(COLOR_X "3. Bot X" "\033[1;33m" " vs " COLOR_O "Jogador O\n");
    printf(COLOR_X "4. Bot X" "\033[1;33m" " vs " COLOR_O "Bot O\n");
    printf("\033[1;33m" "0. Sair\n");
    printf("===============================\n" RESET);
    printf("\nEscolha uma opcao: ");
}

/* função principal - gerencia todo o fluxo do jogo */
int main() {
    int modo;
    
    while (1) {
        print_menu();
        scanf("%d", &modo);
        getchar(); // limpa o buffer do teclado
        
        if (modo == 0) {
            printf("\nObrigado por jogar! Ate mais!\n");
            return 0;
        }
        
        if (modo < 1 || modo > 4) {
            printf(COLOR_MSG "\nOpcao invalida! Tente novamente.\n" RESET);
            SLEEP(1500);
            continue;
        }
        
        clear_screen();
        print_header();
        
        // cria o grafo com todos estados possíveis
        Graph *g = criar_grafo_jogo();
        Vertex *atual = g->first;  // estado inicial: tabuleiro vazio
        char turno = 'X';  // X sempre começa
        
        // explicação do jogo
        printf("\n" COLOR_MSG "=== COMO JOGAR ==================\n" RESET);
        printf("Use numeros de 0 a 8 ou formato linha,coluna\n");
        printf("Exemplo: '4' ou '1,1' para o centro\n\n");
        printf("Pressione Enter para comecar...");
        getchar();
        
        // loop principal da partida
        while (1) {
            clear_screen();
            print_header();
            
            Estado *e = (Estado *) atual->value;
            print_tab(e->board);
            print_status(e, turno);

            if (e->status != 0) {  // jogo terminou
                SLEEP(2000);
                break;
            }

            // lógica de controle de turnos baseada no modo escolhido
            if ((modo == 3 || modo == 4) && turno == 'X') {
                printf(COLOR_X "Bot X" RESET " esta pensando...\n");
                SLEEP(1000);
                
                Vertex *prox = bot_escolhe_jogada(g, atual, 'X');
                if (prox == NULL) {
                    printf(COLOR_MSG "Erro: bot sem jogada valida.\n" RESET);
                    break;
                }
                atual = prox;
                turno = 'O';
                continue;
            }

            if ((modo == 2 || modo == 4) && turno == 'O') {
                printf(COLOR_O "Bot O" RESET " esta pensando...\n");
                SLEEP(1000);
                
                Vertex *prox = bot_escolhe_jogada(g, atual, 'O');
                if (prox == NULL) {
                    printf(COLOR_MSG "Erro: bot sem jogada valida.\n" RESET);
                    break;
                }
                atual = prox;
                turno = 'X';
                continue;
            }

            if ((modo == 1 || modo == 2) && turno == 'X') {
                jogada_humana(&atual, 'X');
                turno = 'O';
                continue;
            }

            if ((modo == 1 || modo == 3) && turno == 'O') {
                jogada_humana(&atual, 'O');
                turno = 'X';
                continue;
            }
        }

        // tela final com resultado
        clear_screen();
        print_header();
        Estado *fim = (Estado *) atual->value;
        print_tab(fim->board);
        print_status(fim, turno);

        printf("\n" COLOR_MSG "=== FIM DE JOGO ================\n" RESET);
        printf("\n1. Jogar novamente\n");
        printf("0. Voltar ao menu\n");
        printf("Escolha: ");
        
        int opcao;
        scanf("%d", &opcao);
        getchar();
        
        if (opcao == 0) {
            continue;
        }
    }

    return 0;
}