#ifndef STATES_H
#define STATES_H

typedef struct {
    char board[10];
    int status;
    // 0 = em jogo
    // 1 = X venceu
    // 2 = O venceu
    // 3 = empate
} Estado;

int conta(char *b, char c);
int venceu(char *b, char p);
int empate(char *b);
int estado_valido(char *b);
char proximo_jogador(char *b);
void avalia_estado(Estado *e);

#endif

