/* bfs.c - Busca em Largura para avaliar estados */
#include "bfs.h"
#include "states.h"

// BFS: encontra distância mínima até vitória/empate
// complexidade: O(V + E) - linear no grafo
int bfs_avaliar(Graph *g, Vertex *origem, char bot) {
    Vertex *fila[1000];      // fila para BFS
    int dist[1000];          // distâncias
    int ini = 0, fim = 0;    // controles da fila
    
    int visit[1000] = {0};   // marca vértices visitados

    // inicia com o estado atual
    fila[fim] = origem;
    dist[fim++] = 0;

    while (ini < fim) {      // enquanto houver vértices
        Vertex *v = fila[ini];
        int d = dist[ini++];
        Estado *e = (Estado *) v->value;

        // checa estados objetivo
        if (e->status == 3) return d + 10;           // empate
        if ((e->status == 1 && bot == 'X') ||        // bot vence
            (e->status == 2 && bot == 'O'))
            return d;                                // distância até vitória

        visit[v->label] = 1;  // marca como visitado

        // expande vértice: visita todos vizinhos
        Edge *ed = v->first;
        while (ed) {
            if (!visit[ed->head->label]) {
                fila[fim] = ed->head;
                dist[fim++] = d + 1;  // distância aumenta
            }
            ed = ed->next;
        }
    }
    return 1000;  // nenhum estado bom encontrado
}