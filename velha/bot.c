/* bot.c - IA usando algoritmo Minimax */
#include <stdio.h>
#include "bot.h"
#include "states.h"
#include "Graph.h"

// avalia estados terminais: vitória=10, derrota=-10, empate=0
// retorna 999 se estado não for terminal
int avaliar_terminal(Estado *e, char bot) {
    if (e->status == 3) return 0;  // empate
    
    if ((bot == 'X' && e->status == 1) ||  // bot X venceu
        (bot == 'O' && e->status == 2))    // bot O venceu
        return 10;
    
    if (e->status == 1 || e->status == 2)  // bot perdeu
        return -10;
    
    return 999;  // estado não terminal
}

// algoritmo Minimax: avalia árvore de jogadas
// MAX quando é vez do bot, MIN quando é adversário
int minimax(Vertex *v, char bot) {
    Estado *e = (Estado *) v->value;
    int val = avaliar_terminal(e, bot);
    
    if (val != 999)  // se estado terminal, retorna valor
        return val;
    
    // descobre quem joga agora
    char vez = proximo_jogador(e->board);
    
    if (vez == bot) {  // vez do bot -> MAX (maximiza)
        int melhor = -1000;
        Edge *ed = v->first;
        while (ed) {
            int r = minimax(ed->head, bot);  // recursão
            if (r > melhor) melhor = r;
            ed = ed->next;
        }
        return melhor;
    } 
    else {  // vez adversário -> MIN (minimiza)
        int pior = 1000;
        Edge *ed = v->first;
        while (ed) {
            int r = minimax(ed->head, bot);  // recursão
            if (r < pior) pior = r;
            ed = ed->next;
        }
        return pior;
    }
}

// escolhe melhor jogada avaliando todas opções com Minimax
Vertex *bot_escolhe_jogada(Graph *g, Vertex *atual, char bot) {
    if (!atual || !atual->first) return NULL;
    
    Edge *e = atual->first;
    Vertex *melhor = NULL;
    int melhor_valor = -1000;
    
    // avalia cada jogada possível
    while (e) {
        int val = minimax(e->head, bot);  // avalia subárvore
        
        if (val > melhor_valor) {  // atualiza melhor
            melhor_valor = val;
            melhor = e->head;
        }
        e = e->next;
    }
    
    return melhor;  // retorna vértice da melhor jogada
}