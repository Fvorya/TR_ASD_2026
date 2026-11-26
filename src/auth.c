#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "friend.h"
#include "storage.h"
#include "utils.h"

/* Validasi input register. Return 1 jika valid, 0 + pesan jika tidak. */
static int validateRegisterInput(const AppContext *ctx, const char *username,
                                 const char *password, const char *fullName)
{
    if (isBlank(username) || isBlank(password) || isBlank(fullName)) {
        printf("Register gagal: input tidak boleh kosong.\n");
        return 0;
    }
    if (!isValidUsername(username)) {
        printf("Register gagal: username hanya boleh huruf, angka, dan underscore (tanpa spasi).\n");
        return 0;
    }
    if ((int)strlen(password) < MIN_PASSWORD_LEN || containsChar(password, ' ') || containsChar(password, '|')) {
        printf("Register gagal: password minimal %d karakter, tanpa spasi dan '|'.\n", MIN_PASSWORD_LEN);
        return 0;
    }
    if (containsChar(fullName, '|')) {
        printf("Register gagal: nama tidak boleh mengandung karakter '|'.\n");
        return 0;
    }
    if (hashTableSearch(&ctx->usernameIndex, username) != NO_USER) {
        printf("Register gagal: username sudah digunakan.\n");
        return 0;
    }
    return 1;
}

int registerUser(AppContext *ctx, const char *username, const char *password, const char *fullName)
{
    User newUser;
    int id;

    if (!validateRegisterInput(ctx, username, password, fullName)) {
        return 0;
    }

    memset(&newUser, 0, sizeof(User));
    copyText(newUser.username, username, MAX_USERNAME_LEN);
    copyText(newUser.password, password, MAX_PASSWORD_LEN);
    copyText(newUser.fullName, fullName, MAX_NAME_LEN);
    newUser.isActive = 1;

    id = userListAdd(&ctx->users, &newUser);
    if (id == NO_USER) {
        printf("Register gagal: kapasitas pengguna penuh (maksimal %d).\n", MAX_USERS);
        return 0;
    }
    hashTableInsert(&ctx->usernameIndex, username, id);
    ctx->userTree = bstInsert(ctx->userTree, username, id);
    saveUsers(ctx);
    printf("Register berhasil! Silakan login, %s.\n", fullName);
    return 1;
}

int loginUser(AppContext *ctx, const char *username, const char *password)
{
    int id;

    if (isBlank(username) || isBlank(password)) {
        printf("Login gagal: username dan password tidak boleh kosong.\n");
        return 0;
    }
    id = hashTableSearch(&ctx->usernameIndex, username);
    if (id == NO_USER || strcmp(ctx->users.data[id].password, password) != 0) {
        printf("Login gagal: username atau password salah.\n");
        return 0;
    }
    ctx->currentUserId = id;
    printf("Login berhasil. Selamat datang, %s!\n", ctx->users.data[id].fullName);
    return 1;
}

/* Riwayat undo hanya berlaku selama sesi login */
void logoutUser(AppContext *ctx)
{
    ctx->currentUserId = NO_USER;
    stackFree(&ctx->activityStack);
    printf("Anda telah logout.\n");
}

/* Hapus akun: putus semua pertemanan, hapus permintaan terkait,
   keluarkan dari hash table & BST, tandai tidak aktif. */
void deleteCurrentAccount(AppContext *ctx)
{
    int me = ctx->currentUserId;
    User *user = &ctx->users.data[me];

    while (ctx->friendGraph.adjList[me] != NULL) {
        breakFriends(ctx, me, ctx->friendGraph.adjList[me]->destId);
    }
    removeRequestsOfUser(ctx, me);
    hashTableRemove(&ctx->usernameIndex, user->username);
    ctx->userTree = bstDelete(ctx->userTree, user->username);
    user->isActive = 0;
    saveAll(ctx);
    printf("Akun '%s' berhasil dihapus.\n", user->username);
    logoutUser(ctx);
}
