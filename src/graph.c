#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

#define NOT_VISITED          (-1)
#define FRIEND_OF_FRIEND     2     /* jarak 2 = teman dari teman */
#define INDENT_WIDTH         4

void graphInit(Graph *graph)
{
    int i;

    for (i = 0; i < MAX_USERS; i++) {
        graph->adjList[i] = NULL;
    }
}

int graphAreFriends(const Graph *graph, int idA, int idB)
{
    const GraphEdge *edge = graph->adjList[idA];

    while (edge != NULL) {
        if (edge->destId == idB) {
            return 1;
        }
        edge = edge->next;
    }
    return 0;
}

/* Tambah sisi satu arah from -> to di depan linked list */
static int addDirectedEdge(Graph *graph, int fromId, int toId)
{
    GraphEdge *edge = (GraphEdge *)malloc(sizeof(GraphEdge));

    if (edge == NULL) {
        return 0;
    }
    edge->destId = toId;
    edge->next = graph->adjList[fromId];
    graph->adjList[fromId] = edge;
    return 1;
}

/* Hapus sisi satu arah from -> to */
static void removeDirectedEdge(Graph *graph, int fromId, int toId)
{
    GraphEdge *current = graph->adjList[fromId];
    GraphEdge *previous = NULL;

    while (current != NULL && current->destId != toId) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        return;
    }
    if (previous == NULL) {
        graph->adjList[fromId] = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
}

/* Pertemanan tidak berarah: simpan A->B dan B->A */
int graphAddEdge(Graph *graph, int idA, int idB)
{
    if (idA == idB || graphAreFriends(graph, idA, idB)) {
        return 0;
    }
    if (!addDirectedEdge(graph, idA, idB)) {
        return 0;
    }
    if (!addDirectedEdge(graph, idB, idA)) {
        removeDirectedEdge(graph, idA, idB);
        return 0;
    }
    return 1;
}

int graphRemoveEdge(Graph *graph, int idA, int idB)
{
    if (!graphAreFriends(graph, idA, idB)) {
        return 0;
    }
    removeDirectedEdge(graph, idA, idB);
    removeDirectedEdge(graph, idB, idA);
    return 1;
}

/* Hitung berapa teman userId yang berjarak 1 dari start (= teman bersama) */
static int countMutualFriends(const Graph *graph, const int distance[], int userId)
{
    const GraphEdge *edge;
    int count = 0;

    for (edge = graph->adjList[userId]; edge != NULL; edge = edge->next) {
        if (distance[edge->destId] == 1) {
            count++;
        }
    }
    return count;
}

/* BFS dari startId. Semua orang dengan jarak >= 2 adalah calon teman,
   urutan BFS otomatis menampilkan yang paling dekat lebih dulu. */
void graphBfsRecommend(const Graph *graph, const UserList *users, int startId)
{
    int distance[MAX_USERS];
    int queue[MAX_USERS];   /* ponytail: array biasa cukup, tiap vertex masuk antrean maksimal sekali */
    int head = 0;
    int tail = 0;
    int found = 0;
    int i, current, next;
    const GraphEdge *edge;
    const User *user;

    for (i = 0; i < MAX_USERS; i++) {
        distance[i] = NOT_VISITED;
    }
    distance[startId] = 0;
    queue[tail++] = startId;

    printf("\n--- Rekomendasi Teman (BFS) ---\n");
    while (head < tail) {
        current = queue[head++];
        for (edge = graph->adjList[current]; edge != NULL; edge = edge->next) {
            next = edge->destId;
            if (distance[next] != NOT_VISITED) {
                continue;
            }
            distance[next] = distance[current] + 1;
            queue[tail++] = next;
            if (distance[next] >= FRIEND_OF_FRIEND) {
                user = userListGet(users, next);
                found++;
                printf("%d. %-15s (%s) | jarak %d | teman bersama: %d\n", found,
                       user->username, user->fullName, distance[next],
                       countMutualFriends(graph, distance, next));
            }
        }
    }
    if (found == 0) {
        printf("Belum ada rekomendasi. Tambah teman dulu agar jaringanmu bertambah.\n");
    }
}

static void dfsVisit(const Graph *graph, const UserList *users, int userId,
                     int visited[], int depth, int *count)
{
    const GraphEdge *edge;
    const User *user = userListGet(users, userId);

    visited[userId] = 1;
    (*count)++;
    printf("%*s- %s (%s)\n", depth * INDENT_WIDTH, "", user->username, user->fullName);

    for (edge = graph->adjList[userId]; edge != NULL; edge = edge->next) {
        if (!visited[edge->destId]) {
            dfsVisit(graph, users, edge->destId, visited, depth + 1, count);
        }
    }
}

/* DFS: tampilkan seluruh jaringan yang terhubung, indentasi = kedalaman penelusuran */
void graphDfsExplore(const Graph *graph, const UserList *users, int startId)
{
    int visited[MAX_USERS] = {0};
    int count = 0;

    printf("\n--- Jelajah Jaringan (DFS) ---\n");
    dfsVisit(graph, users, startId, visited, 0, &count);
    printf("Total orang di jaringanmu: %d (tidak termasuk kamu)\n", count - 1);
}

void graphFree(Graph *graph)
{
    int i;
    GraphEdge *current;
    GraphEdge *next;

    for (i = 0; i < MAX_USERS; i++) {
        current = graph->adjList[i];
        while (current != NULL) {
            next = current->next;
            free(current);
            current = next;
        }
        graph->adjList[i] = NULL;
    }
}
