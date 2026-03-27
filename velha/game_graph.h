#ifndef GAME_GRAPH_H
#define GAME_GRAPH_H

#include "Graph.h"
#include "states.h"

Graph *criar_grafo_jogo();
void gerar_estados(Graph *g, Vertex *v);
Vertex *buscar_estado(Graph *g, char *board);

#endif
