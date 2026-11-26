#include <stdio.h>
#include "friend.h"
#include "storage.h"
#include "utils.h"

#define CHOICE_LATER   0
#define CHOICE_ACCEPT  1
#define CHOICE_REJECT  2

int makeFriends(AppContext *ctx, int idA, int idB)
{
    if (!graphAddEdge(&ctx->friendGraph, idA, idB)) {
        return 0;
    }
    ctx->users.data[idA].friendCount++;
    ctx->users.data[idB].friendCount++;
    return 1;
}

int breakFriends(AppContext *ctx, int idA, int idB)
{
    if (!graphRemoveEdge(&ctx->friendGraph, idA, idB)) {
        return 0;
    }
    ctx->users.data[idA].friendCount--;
    ctx->users.data[idB].friendCount--;
    return 1;
}

static const User *getUser(const AppContext *ctx, int id)
{
    return &ctx->users.data[id];
}

/* Baca username lalu cari id-nya lewat hash table. NO_USER + pesan jika gagal. */
static int readTargetUser(const AppContext *ctx, const char *prompt)
{
    char username[MAX_USERNAME_LEN];
    int id;

    readString(prompt, username, sizeof(username));
    if (isBlank(username)) {
        printf("Username tidak boleh kosong.\n");
        return NO_USER;
    }
    id = hashTableSearch(&ctx->usernameIndex, username);
    if (id == NO_USER) {
        printf("Username '%s' tidak ditemukan.\n", username);
    }
    return id;
}

static void recordAction(AppContext *ctx, ActionType type, int targetId)
{
    Action action;

    action.type = type;
    action.actorId = ctx->currentUserId;
    action.targetId = targetId;
    push(&ctx->activityStack, action);
}

int countIncomingRequests(const AppContext *ctx)
{
    const QueueNode *node;
    int count = 0;

    for (node = ctx->requestQueue.front; node != NULL; node = node->next) {
        if (node->request.toId == ctx->currentUserId) {
            count++;
        }
    }
    return count;
}

void showMyProfile(const AppContext *ctx)
{
    const User *me = getUser(ctx, ctx->currentUserId);

    printf("\n--- Profil Saya ---\n");
    printf("Username          : %s\n", me->username);
    printf("Nama lengkap      : %s\n", me->fullName);
    printf("Jumlah teman      : %d\n", me->friendCount);
    printf("Permintaan masuk  : %d\n", countIncomingRequests(ctx));
}

void showMyFriends(const AppContext *ctx)
{
    const GraphEdge *edge = ctx->friendGraph.adjList[ctx->currentUserId];
    const User *friendUser;
    int number = 0;

    printf("\n--- Daftar Teman ---\n");
    for (; edge != NULL; edge = edge->next) {
        friendUser = getUser(ctx, edge->destId);
        number++;
        printf("%d. %-15s (%s)\n", number, friendUser->username, friendUser->fullName);
    }
    if (number == 0) {
        printf("Kamu belum punya teman. Kirim permintaan pertemanan dulu!\n");
    }
}

void sendFriendRequest(AppContext *ctx)
{
    int me = ctx->currentUserId;
    int target = readTargetUser(ctx, "Username tujuan: ");
    FriendRequest request;

    if (target == NO_USER) {
        return;
    }
    if (target == me) {
        printf("Tidak bisa mengirim permintaan ke diri sendiri.\n");
        return;
    }
    if (graphAreFriends(&ctx->friendGraph, me, target)) {
        printf("Kamu sudah berteman dengan %s.\n", getUser(ctx, target)->username);
        return;
    }
    if (queueContains(&ctx->requestQueue, me, target)) {
        printf("Permintaan ke %s sudah dikirim, tunggu konfirmasinya.\n", getUser(ctx, target)->username);
        return;
    }
    if (queueContains(&ctx->requestQueue, target, me)) {
        printf("%s sudah mengirim permintaan ke kamu. Buka menu 'Permintaan masuk'.\n", getUser(ctx, target)->username);
        return;
    }

    request.fromId = me;
    request.toId = target;
    if (!enqueue(&ctx->requestQueue, request)) {
        printf("Gagal mengirim permintaan (memori tidak cukup).\n");
        return;
    }
    saveRequests(ctx);
    printf("Permintaan pertemanan ke %s berhasil dikirim.\n", getUser(ctx, target)->username);
}

/* Proses antrean secara FIFO. Antrean diputar satu kali penuh:
   permintaan milik orang lain / yang ditunda dimasukkan lagi ke belakang. */
void processFriendRequests(AppContext *ctx)
{
    int me = ctx->currentUserId;
    int total = ctx->requestQueue.size;
    int handled = 0;
    int i, choice;
    FriendRequest request;
    const User *sender;

    printf("\n--- Permintaan Pertemanan Masuk ---\n");
    for (i = 0; i < total; i++) {
        dequeue(&ctx->requestQueue, &request);
        if (request.toId != me) {
            enqueue(&ctx->requestQueue, request);
            continue;
        }

        handled++;
        sender = getUser(ctx, request.fromId);
        printf("\nDari: %s (%s)\n", sender->username, sender->fullName);
        choice = readInt("1. Terima  2. Tolak  0. Nanti saja\nPilih: ", CHOICE_LATER, CHOICE_REJECT);

        if (choice == CHOICE_ACCEPT) {
            if (makeFriends(ctx, me, request.fromId)) {
                recordAction(ctx, ACTION_ADD_FRIEND, request.fromId);
                printf("Kamu sekarang berteman dengan %s.\n", sender->username);
            } else {
                printf("Kamu sudah berteman dengan %s.\n", sender->username);
            }
        } else if (choice == CHOICE_REJECT) {
            printf("Permintaan dari %s ditolak.\n", sender->username);
        } else if (choice == CHOICE_LATER) {
            enqueue(&ctx->requestQueue, request);
            printf("Permintaan disimpan untuk nanti.\n");
        }
    }

    if (handled == 0) {
        printf("Tidak ada permintaan pertemanan masuk.\n");
        return;
    }
    saveFriendships(ctx);
    saveRequests(ctx);
}

void removeFriend(AppContext *ctx)
{
    int me = ctx->currentUserId;
    int target = readTargetUser(ctx, "Username teman yang dihapus: ");

    if (target == NO_USER) {
        return;
    }
    if (!breakFriends(ctx, me, target)) {
        printf("%s bukan temanmu.\n", getUser(ctx, target)->username);
        return;
    }
    recordAction(ctx, ACTION_REMOVE_FRIEND, target);
    saveFriendships(ctx);
    printf("%s dihapus dari daftar teman. (Bisa di-undo)\n", getUser(ctx, target)->username);
}

/* Ambil aksi terakhir dari stack lalu lakukan kebalikannya */
void undoLastAction(AppContext *ctx)
{
    Action action;
    const User *target;

    if (!pop(&ctx->activityStack, &action)) {
        printf("Tidak ada aktivitas yang bisa di-undo.\n");
        return;
    }
    target = userListGet(&ctx->users, action.targetId);
    if (target == NULL) {
        printf("Undo gagal: akun tersebut sudah dihapus.\n");
        return;
    }

    if (action.type == ACTION_ADD_FRIEND) {
        if (breakFriends(ctx, action.actorId, action.targetId)) {
            printf("Undo: pertemanan dengan %s dibatalkan.\n", target->username);
        } else {
            printf("Undo gagal: kamu sudah tidak berteman dengan %s.\n", target->username);
        }
    } else {
        if (makeFriends(ctx, action.actorId, action.targetId)) {
            printf("Undo: %s kembali menjadi temanmu.\n", target->username);
        } else {
            printf("Undo gagal: kamu sudah berteman lagi dengan %s.\n", target->username);
        }
    }
    saveFriendships(ctx);
}

void showActivityHistory(const AppContext *ctx)
{
    const StackNode *node = ctx->activityStack.top;
    const char *description;
    int number = 0;

    printf("\n--- Riwayat Aktivitas (terbaru di atas) ---\n");
    for (; node != NULL; node = node->next) {
        number++;
        description = (node->action.type == ACTION_ADD_FRIEND) ? "Menerima pertemanan dengan" : "Menghapus teman";
        printf("%d. %s %s\n", number, description, getUser(ctx, node->action.targetId)->username);
    }
    if (number == 0) {
        printf("Belum ada aktivitas pada sesi ini.\n");
    }
}

/* Buang semua permintaan yang melibatkan userId (dipakai saat hapus akun) */
void removeRequestsOfUser(AppContext *ctx, int userId)
{
    int total = ctx->requestQueue.size;
    int i;
    FriendRequest request;

    for (i = 0; i < total; i++) {
        dequeue(&ctx->requestQueue, &request);
        if (request.fromId != userId && request.toId != userId) {
            enqueue(&ctx->requestQueue, request);
        }
    }
}
