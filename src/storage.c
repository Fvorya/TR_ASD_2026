#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"
#include "friend.h"
#include "utils.h"

/* Format users.txt (satu baris = satu akun, nomor baris = id):
   username|password|nama lengkap|aktif(1/0)
   friendships.txt : idA idB
   requests.txt    : fromId toId   (urutan baris = urutan antrean) */

#define FIELD_SEPARATOR "|"
#define LINE_END        "\r\n"

static int isValidId(const AppContext *ctx, int id)
{
    return userListGet(&ctx->users, id) != NULL;
}

/* Pecah satu baris users.txt menjadi struct User. Return 1 jika format benar. */
static int parseUserLine(char *line, User *user)
{
    char *username = strtok(line, FIELD_SEPARATOR);
    char *password = strtok(NULL, FIELD_SEPARATOR);
    char *fullName = strtok(NULL, FIELD_SEPARATOR);
    char *active = strtok(NULL, LINE_END);

    if (username == NULL || password == NULL || fullName == NULL || active == NULL) {
        return 0;
    }
    memset(user, 0, sizeof(User));
    copyText(user->username, username, MAX_USERNAME_LEN);
    copyText(user->password, password, MAX_PASSWORD_LEN);
    copyText(user->fullName, fullName, MAX_NAME_LEN);
    user->isActive = (atoi(active) == 1);
    return 1;
}

static void loadUsers(AppContext *ctx)
{
    FILE *file = fopen(USERS_FILE, "r");
    char line[MAX_LINE_LEN];
    User user;
    int id;

    if (file == NULL) {
        return;   /* belum ada data (pertama kali dijalankan) */
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        if (!parseUserLine(line, &user)) {
            continue;
        }
        id = userListAdd(&ctx->users, &user);
        if (id == NO_USER) {
            break;
        }
        if (user.isActive) {
            hashTableInsert(&ctx->usernameIndex, user.username, id);
            ctx->userTree = bstInsert(ctx->userTree, user.username, id);
        }
    }
    fclose(file);
}

static void loadFriendships(AppContext *ctx)
{
    FILE *file = fopen(FRIENDSHIPS_FILE, "r");
    int idA, idB;

    if (file == NULL) {
        return;
    }
    while (fscanf(file, "%d %d", &idA, &idB) == 2) {
        if (isValidId(ctx, idA) && isValidId(ctx, idB)) {
            makeFriends(ctx, idA, idB);
        }
    }
    fclose(file);
}

static void loadRequests(AppContext *ctx)
{
    FILE *file = fopen(REQUESTS_FILE, "r");
    FriendRequest request;

    if (file == NULL) {
        return;
    }
    while (fscanf(file, "%d %d", &request.fromId, &request.toId) == 2) {
        if (isValidId(ctx, request.fromId) && isValidId(ctx, request.toId)) {
            enqueue(&ctx->requestQueue, request);
        }
    }
    fclose(file);
}

void loadAll(AppContext *ctx)
{
    loadUsers(ctx);
    loadFriendships(ctx);
    loadRequests(ctx);
}

static FILE *openForWrite(const char *path)
{
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        printf("Peringatan: gagal menyimpan ke %s (pastikan folder data/ ada).\n", path);
    }
    return file;
}

void saveUsers(const AppContext *ctx)
{
    FILE *file = openForWrite(USERS_FILE);
    const User *user;
    int i;

    if (file == NULL) {
        return;
    }
    for (i = 0; i < ctx->users.count; i++) {
        user = &ctx->users.data[i];
        fprintf(file, "%s|%s|%s|%d\n", user->username, user->password, user->fullName, user->isActive);
    }
    fclose(file);
}

void saveFriendships(const AppContext *ctx)
{
    FILE *file = openForWrite(FRIENDSHIPS_FILE);
    const GraphEdge *edge;
    int i;

    if (file == NULL) {
        return;
    }
    for (i = 0; i < ctx->users.count; i++) {
        for (edge = ctx->friendGraph.adjList[i]; edge != NULL; edge = edge->next) {
            if (i < edge->destId) {   /* tulis sekali saja per pasangan */
                fprintf(file, "%d %d\n", i, edge->destId);
            }
        }
    }
    fclose(file);
}

void saveRequests(const AppContext *ctx)
{
    FILE *file = openForWrite(REQUESTS_FILE);
    const QueueNode *node;

    if (file == NULL) {
        return;
    }
    for (node = ctx->requestQueue.front; node != NULL; node = node->next) {
        fprintf(file, "%d %d\n", node->request.fromId, node->request.toId);
    }
    fclose(file);
}

void saveAll(const AppContext *ctx)
{
    saveUsers(ctx);
    saveFriendships(ctx);
    saveRequests(ctx);
}
