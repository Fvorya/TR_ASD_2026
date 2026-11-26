#include <stdio.h>
#include <stdlib.h>
#include "explore.h"
#include "sorting.h"
#include "searching.h"
#include "utils.h"

#define MENU_BACK 0

/* Salin user yang aktif ke array baru (malloc). Pemanggil wajib free(*out).
   Return jumlah user, atau -1 jika malloc gagal. */
static int copyActiveUsers(const UserList *list, User **out)
{
    int i;
    int n = 0;

    *out = (User *)malloc((list->count + 1) * sizeof(User));
    if (*out == NULL) {
        printf("Memori tidak cukup.\n");
        return -1;
    }
    for (i = 0; i < list->count; i++) {
        if (list->data[i].isActive) {
            (*out)[n] = list->data[i];
            n++;
        }
    }
    return n;
}

static void printUserRow(int number, const User *user)
{
    printf("%-4d %-18s %-30s %d\n", number, user->username, user->fullName, user->friendCount);
}

static void printUserTable(const User *arr, int n)
{
    int i;

    printf("%-4s %-18s %-30s %s\n", "No", "Username", "Nama Lengkap", "Teman");
    for (i = 0; i < n; i++) {
        printUserRow(i + 1, &arr[i]);
    }
}

void sortUsersMenu(const AppContext *ctx)
{
    User *arr;
    int n, keyChoice, algoChoice, orderChoice;
    SortKey key;
    SortOrder order;

    keyChoice = readInt("\nUrutkan berdasarkan:\n1. Username\n2. Jumlah teman\n0. Kembali\nPilih: ", 0, 2);
    if (keyChoice == MENU_BACK) {
        return;
    }
    algoChoice = readInt("Algoritma:\n1. Bubble Sort\n2. Insertion Sort\n0. Kembali\nPilih: ", 0, 2);
    if (algoChoice == MENU_BACK) {
        return;
    }
    orderChoice = readInt("Urutan:\n1. Ascending\n2. Descending\n0. Kembali\nPilih: ", 0, 2);
    if (orderChoice == MENU_BACK) {
        return;
    }

    n = copyActiveUsers(&ctx->users, &arr);
    if (n < 0) {
        return;
    }
    key = (keyChoice == 1) ? SORT_BY_USERNAME : SORT_BY_FRIEND_COUNT;
    order = (orderChoice == 1) ? ORDER_ASCENDING : ORDER_DESCENDING;
    if (algoChoice == 1) {
        bubbleSortUsers(arr, n, key, order);
    } else {
        insertionSortUsers(arr, n, key, order);
    }

    printf("\n--- Hasil Pengurutan (%s) ---\n", (algoChoice == 1) ? "Bubble Sort" : "Insertion Sort");
    printUserTable(arr, n);
    free(arr);
}

static void searchByName(const User *arr, int n)
{
    char keyword[MAX_NAME_LEN];
    int index, found = 0;

    readString("Kata kunci nama: ", keyword, sizeof(keyword));
    if (isBlank(keyword)) {
        printf("Kata kunci tidak boleh kosong.\n");
        return;
    }
    index = sequentialSearchByName(arr, n, keyword, 0);
    while (index != NO_USER) {
        found++;
        printUserRow(found, &arr[index]);
        index = sequentialSearchByName(arr, n, keyword, index + 1);
    }
    if (found == 0) {
        printf("Tidak ada pengguna dengan nama mengandung '%s'.\n", keyword);
    }
}

static void searchByUsername(User *arr, int n)
{
    char username[MAX_USERNAME_LEN];
    int index;

    readString("Username (harus persis): ", username, sizeof(username));
    if (isBlank(username)) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    insertionSortUsers(arr, n, SORT_BY_USERNAME, ORDER_ASCENDING);   /* binary search butuh data terurut */
    index = binarySearchByUsername(arr, n, username);
    if (index == NO_USER) {
        printf("Pengguna dengan username '%s' tidak ditemukan.\n", username);
        return;
    }
    printUserRow(1, &arr[index]);
}

void searchUsersMenu(const AppContext *ctx)
{
    User *arr;
    int n;
    int choice = readInt("\nCari pengguna:\n1. Berdasarkan nama (Sequential Search)\n"
                         "2. Berdasarkan username (Binary Search)\n0. Kembali\nPilih: ", 0, 2);

    if (choice == MENU_BACK) {
        return;
    }
    n = copyActiveUsers(&ctx->users, &arr);
    if (n < 0) {
        return;
    }
    if (choice == 1) {
        searchByName(arr, n);
    } else {
        searchByUsername(arr, n);
    }
    free(arr);
}

static void showUserFromTree(const AppContext *ctx)
{
    char username[MAX_USERNAME_LEN];
    const BstNode *node;

    readString("Username: ", username, sizeof(username));
    if (isBlank(username)) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    node = bstSearch(ctx->userTree, username);
    if (node == NULL) {
        printf("Username '%s' tidak ada di direktori.\n", username);
        return;
    }
    printf("%-4s %-18s %-30s %s\n", "No", "Username", "Nama Lengkap", "Teman");
    printUserRow(1, &ctx->users.data[node->userId]);
}

/* Direktori pengguna memakai Binary Search Tree (kunci = username) */
void directoryMenu(const AppContext *ctx)
{
    int choice = readInt("\n--- Direktori Pengguna (BST) ---\n1. In-order (urut abjad)\n2. Pre-order\n"
                         "3. Post-order\n4. Cari username di BST\n0. Kembali\nPilih: ", 0, 4);

    switch (choice) {
    case 1:
        bstInOrder(ctx->userTree);
        printf("\n");
        break;
    case 2:
        bstPreOrder(ctx->userTree);
        printf("\n");
        break;
    case 3:
        bstPostOrder(ctx->userTree);
        printf("\n");
        break;
    case 4:
        showUserFromTree(ctx);
        break;
    default:
        break;
    }
}

void recommendFriends(const AppContext *ctx)
{
    graphBfsRecommend(&ctx->friendGraph, &ctx->users, ctx->currentUserId);
}

void exploreNetwork(const AppContext *ctx)
{
    graphDfsExplore(&ctx->friendGraph, &ctx->users, ctx->currentUserId);
}
