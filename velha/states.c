#include "states.h"

// conta quantas vezes o caractere c aparece no tabuleiro
int conta(char *b, char c) {
    int i, k = 0;
    for (i = 0; i < 9; i++)
        if (b[i] == c) k++;
    return k;
}

// verifica se o jogador p venceu no tabuleiro b
// testa as 8 combinações possíveis (3 linhas, 3 colunas, 2 diagonais)
int venceu(char *b, char p) {
    int w[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // linhas 
        {0,3,6},{1,4,7},{2,5,8}, // colunas 
        {0,4,8},{2,4,6} // diagonais
    };
    int i;
    for (i = 0; i < 8; i++)
        if (b[w[i][0]] == p && b[w[i][1]] == p && b[w[i][2]] == p)
            return 1; // vitória
    return 0; // não venceu
}

// verifica se o tabuleiro está completamente preenchido (empate)
int empate(char *b) {
    int i;
    for (i = 0; i < 9; i++)
        if (b[i] == '_') return 0; // ainda há espaço vazio
    return 1; // tabuleiro cheio
}

// valida se um estado de tabuleiro segue as regras do jogo
int estado_valido(char *b) {
    int x = conta(b, 'X');
    int o = conta(b, 'O');

    if (o > x) return 0; // O não pode ter mais peças que X
    if (x > o + 1) return 0; // X não pode ter mais que uma peça extra
    if (venceu(b,'X') && venceu(b,'O')) return 0; // ambos não podem vencer
    if (venceu(b,'X') && x == o) return 0; // X venceu mas tem mesmo número de peças
    if (venceu(b,'O') && x > o) return 0; // O venceu mas tem menos peças

    return 1; // estado válido
}

// determina quem é o próximo jogador baseado no tabuleiro
char proximo_jogador(char *b) {
    return (conta(b,'X') == conta(b,'O')) ? 'X' : 'O';
}

// avalia o estado e define seu status (0=em jogo, 1=X venceu, 2=O venceu, 3=empate)
void avalia_estado(Estado *e) {
    if (venceu(e->board,'X')) e->status = 1;
    else if (venceu(e->board,'O')) e->status = 2;
    else if (empate(e->board)) e->status = 3;
    else e->status = 0;
}