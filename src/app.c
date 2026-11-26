#include <stdio.h>
#include "app.h"
#include "auth.h"
#include "friend.h"
#include "explore.h"
#include "storage.h"
#include "utils.h"

typedef enum {
    START_EXIT = 0,
    START_REGISTER,
    START_LOGIN,
    START_MENU_COUNT = START_LOGIN
} StartMenuOption;

typedef enum {
    MENU_LOGOUT = 0,
    MENU_PROFILE,
    MENU_FRIEND_LIST,
    MENU_SEND_REQUEST,
    MENU_INCOMING_REQUESTS,
    MENU_REMOVE_FRIEND,
    MENU_UNDO,
    MENU_HISTORY,
    MENU_SORT_USERS,
    MENU_SEARCH_USERS,
    MENU_DIRECTORY,
    MENU_RECOMMEND,
    MENU_EXPLORE,
    MENU_DELETE_ACCOUNT,
    MAIN_MENU_COUNT = MENU_DELETE_ACCOUNT
} MainMenuOption;

void appInit(AppContext *ctx)
{
    userListInit(&ctx->users);
    hashTableInit(&ctx->usernameIndex);
    ctx->userTree = NULL;
    graphInit(&ctx->friendGraph);
    queueInit(&ctx->requestQueue);
    stackInit(&ctx->activityStack);
    ctx->currentUserId = NO_USER;
    loadAll(ctx);
}

static void handleRegister(AppContext *ctx)
{
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    char fullName[MAX_NAME_LEN];

    printf("\n--- Register ---\n");
    readString("Username     : ", username, sizeof(username));
    readString("Password     : ", password, sizeof(password));
    readString("Nama lengkap : ", fullName, sizeof(fullName));
    registerUser(ctx, username, password, fullName);
}

static int handleLogin(AppContext *ctx)
{
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];

    printf("\n--- Login ---\n");
    readString("Username : ", username, sizeof(username));
    readString("Password : ", password, sizeof(password));
    return loginUser(ctx, username, password);
}

/* Return 1 jika akun dihapus (sesi langsung berakhir) */
static int handleDeleteAccount(AppContext *ctx)
{
    int confirm = readInt("Yakin hapus akun? Semua pertemanan ikut hilang. (1 = Ya, 0 = Batal): ", 0, 1);

    if (confirm == 0) {
        printf("Hapus akun dibatalkan.\n");
        return 0;
    }
    deleteCurrentAccount(ctx);
    return 1;
}

static void printMainMenu(const AppContext *ctx)
{
    printf("\n=========== MINI SOCIAL NETWORK ===========\n");
    printf("Login sebagai: %s | Permintaan masuk: %d\n",
           ctx->users.data[ctx->currentUserId].username, countIncomingRequests(ctx));
    printf(" 1. Profil saya\n");
    printf(" 2. Daftar teman\n");
    printf(" 3. Kirim permintaan pertemanan\n");
    printf(" 4. Permintaan masuk (Queue)\n");
    printf(" 5. Hapus teman\n");
    printf(" 6. Undo aktivitas terakhir (Stack)\n");
    printf(" 7. Riwayat aktivitas\n");
    printf(" 8. Urutkan pengguna (Sorting)\n");
    printf(" 9. Cari pengguna (Searching)\n");
    printf("10. Direktori pengguna (BST)\n");
    printf("11. Rekomendasi teman (Graph BFS)\n");
    printf("12. Jelajah jaringan (Graph DFS)\n");
    printf("13. Hapus akun\n");
    printf(" 0. Logout\n");
}

static void runMainMenu(AppContext *ctx)
{
    int choice;

    do {
        printMainMenu(ctx);
        choice = readInt("Pilih menu: ", MENU_LOGOUT, MAIN_MENU_COUNT);
        switch (choice) {
        case MENU_PROFILE:           showMyProfile(ctx);         break;
        case MENU_FRIEND_LIST:       showMyFriends(ctx);         break;
        case MENU_SEND_REQUEST:      sendFriendRequest(ctx);     break;
        case MENU_INCOMING_REQUESTS: processFriendRequests(ctx); break;
        case MENU_REMOVE_FRIEND:     removeFriend(ctx);          break;
        case MENU_UNDO:              undoLastAction(ctx);        break;
        case MENU_HISTORY:           showActivityHistory(ctx);   break;
        case MENU_SORT_USERS:        sortUsersMenu(ctx);         break;
        case MENU_SEARCH_USERS:      searchUsersMenu(ctx);       break;
        case MENU_DIRECTORY:         directoryMenu(ctx);         break;
        case MENU_RECOMMEND:         recommendFriends(ctx);      break;
        case MENU_EXPLORE:           exploreNetwork(ctx);        break;
        case MENU_DELETE_ACCOUNT:
            if (handleDeleteAccount(ctx)) {
                return;
            }
            break;
        default:
            break;
        }
        if (choice != MENU_LOGOUT) {
            pauseAndClear();
        }
    } while (choice != MENU_LOGOUT);
    logoutUser(ctx);
}

void appRun(AppContext *ctx)
{
    int choice;

    do {
        printf("\n===== MINI SOCIAL NETWORK =====\n");
        printf("1. Register\n2. Login\n0. Keluar\n");
        choice = readInt("Pilih menu: ", START_EXIT, START_MENU_COUNT);
        if (choice == START_REGISTER) {
            handleRegister(ctx);
        } else if (choice == START_LOGIN && handleLogin(ctx)) {
            pauseAndClear();
            runMainMenu(ctx);
        }
        if (choice != START_EXIT) {
            pauseAndClear();
        }
    } while (choice != START_EXIT);
    printf("Terima kasih telah menggunakan Mini Social Network!\n");
}

void appShutdown(AppContext *ctx)
{
    userListFree(&ctx->users);
    hashTableFree(&ctx->usernameIndex);
    bstFree(ctx->userTree);
    ctx->userTree = NULL;
    graphFree(&ctx->friendGraph);
    queueFree(&ctx->requestQueue);
    stackFree(&ctx->activityStack);
}
