#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "List.h"

typedef struct Node Node;

struct Node {
    int value;
    Node *next;
};

struct List {
    int length;
    Node *first;
};

List *List_alloc() {
    List *l = malloc(sizeof(List));

    if (l) {
        l->length = 0;
        l->first = NULL;
    }

    return l;
}

void List_free(List *l) {
    Node *n, *aux;

    if (l) {
        n = l->first;
        free(l);

        while (n) {
            aux = n->next;
            free(n);
            n = aux;
        }
    }
}

void List_insert(List *l, int item) {
    Node *new;

    if (l) {
        new = malloc(sizeof(Node));
        new->value = item;
        new->next = NULL;

        new->next = l->first;
        l->first = new;
        l->length++;
    }
}

void List_print(List *l) {
    Node *n;

    if (l) {
        n = l->first;
        while (n) {
            printf("%d ", n->value);
            n = n->next;
        }
        printf("\n");
    }
}

int List_getLength(List *l) {
    if (l)
        return l->length;
    return 0;
}

void List_insertSorted(List *l, int item) {
    Node *new = NULL, *current = NULL, *previous = NULL;

    if (l) {
        new = malloc(sizeof(Node));
        new->value = item;
        new->next = NULL;
        
        if (l->length == 0) {
            l->first = new;
        } 
        else {
            current = l->first;
            while (current) {
                if (new->value <= current->value) {
                    if (previous)
                        previous->next = new;
                    else
                        l->first = new;

                    new->next = current;
                    break;
                }
                else {
                    if (current->next == NULL) {
                        current->next = new;
                        break;
                    }
                }

                previous = current;
                current = current->next;
            }
        }

        l->length++;
    }
}