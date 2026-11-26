#ifndef GRAPH_H
#define GRAPH_H

#include "config.h"
#include "user.h"

/* Adjacency list: vertex = userId, edge = pertemanan (tidak berarah) */
typedef struct GraphEdge {
    int destId;
    struct GraphEdge *next;
} GraphEdge;

typedef struct {
    GraphEdge *adjList[MAX_USERS];
} Graph;

void graphInit(Graph *graph);
int  graphAddEdge(Graph *graph, int idA, int idB);      /* 1 = berhasil */
int  graphRemoveEdge(Graph *graph, int idA, int idB);   /* 1 = berhasil */
int  graphAreFriends(const Graph *graph, int idA, int idB);
void graphBfsRecommend(const Graph *graph, const UserList *users, int startId); /* rekomendasi teman + jarak */
void graphDfsExplore(const Graph *graph, const UserList *users, int startId);   /* telusuri jaringan */
void graphFree(Graph *graph);

#endif
