#ifndef APP_H
#define APP_H

#include "user.h"
#include "hashtable.h"
#include "bst.h"
#include "graph.h"
#include "queue.h"
#include "stack.h"

/* Seluruh state program dikumpulkan di sini agar tidak memakai variabel global */
typedef struct {
    UserList  users;          /* Topik 2: array dinamis */
    HashTable usernameIndex;  /* Topik 6: login & cek username unik */
    BstNode  *userTree;       /* Topik 7: BST berdasarkan username */
    Graph     friendGraph;    /* Topik 8: relasi pertemanan */
    Queue     requestQueue;   /* Topik 4: antrean friend request */
    Stack     activityStack;  /* Topik 4: riwayat / undo */
    int       currentUserId;  /* NO_USER jika belum login */
} AppContext;

void appInit(AppContext *ctx);
void appRun(AppContext *ctx);
void appShutdown(AppContext *ctx);

#endif
