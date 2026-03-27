/* game_graph.c - geração do grafo de estados do jogo */
#include <stdlib.h>
#include <string.h>
#include "game_graph.h"

/* busca estado pelo tabuleiro */
Vertex *buscar_estado(Graph *g, char *board) {
    Vertex *v = g->first;
    while (v) {
        Estado *e = (Estado *) v->value;
        if (strcmp(e->board, board) == 0)
            return v;
        v = v->next;
    }
    return NULL;
}

void gerar_estados(Graph *g, Vertex *v) {
    Estado *atual = (Estado *) v->value;

    if (atual->status != 0) return;  // estado terminal, para recursão

    char jog = proximo_jogador(atual->board);  // quem joga agora

    for (int i = 0; i < 9; i++) {
        if (atual->board[i] == '_') {
            Estado *novo = malloc(sizeof(Estado));
            strcpy(novo->board, atual->board);
            novo->board[i] = jog;  // faz a jogada

            if (!estado_valido(novo->board)) {  // valida regras
                free(novo);
                continue;
            }

            avalia_estado(novo);  // atualiza status (vitória/empate)

            // busca se estado já existe no grafo
            Vertex *dest = buscar_estado(g, novo->board);

            if (!dest) {  // estado novo
                Graph_insertVertex(g, novo);
                dest = g->last;
                gerar_estados(g, dest);  // recursão: gera a partir dele
            } else {  // estado já existe
                free(novo);  // libera memória duplicada
            }

            // cria aresta: transição do estado atual para o novo
            Graph_insertEdge(g, v->label, dest->label, NULL);
        }
    }
}

Graph *criar_grafo_jogo() {
    Graph *g = Graph_alloc();  // grafo vazio

    Estado *ini = malloc(sizeof(Estado));
    strcpy(ini->board, "_________");  // tabuleiro vazio
    avalia_estado(ini);

    Graph_insertVertex(g, ini);  // insere estado inicial

    gerar_estados(g, g->first);  // gera todos estados recursivamente

    return g;  // grafo completo com todos estados
}