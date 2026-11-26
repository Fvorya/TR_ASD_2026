#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"
#include "utils.h"

static BstNode *createNode(const char *username, int userId)
{
    BstNode *node = (BstNode *)malloc(sizeof(BstNode));

    if (node == NULL) {
        return NULL;
    }
    copyText(node->username, username, MAX_USERNAME_LEN);
    node->userId = userId;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Kiri = username lebih kecil (alfabet), kanan = lebih besar. Duplikat diabaikan. */
BstNode *bstInsert(BstNode *root, const char *username, int userId)
{
    int cmp;

    if (root == NULL) {
        return createNode(username, userId);
    }
    cmp = strcmp(username, root->username);
    if (cmp < 0) {
        root->left = bstInsert(root->left, username, userId);
    } else if (cmp > 0) {
        root->right = bstInsert(root->right, username, userId);
    }
    return root;
}

BstNode *bstSearch(BstNode *root, const char *username)
{
    int cmp;

    while (root != NULL) {
        cmp = strcmp(username, root->username);
        if (cmp == 0) {
            return root;
        }
        root = (cmp < 0) ? root->left : root->right;
    }
    return NULL;
}

static BstNode *findMin(BstNode *root)
{
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

/* Hapus node: 0 atau 1 anak -> diganti anaknya,
   2 anak -> diganti successor (node terkecil di subtree kanan). */
BstNode *bstDelete(BstNode *root, const char *username)
{
    int cmp;
    BstNode *child;
    BstNode *successor;

    if (root == NULL) {
        return NULL;
    }
    cmp = strcmp(username, root->username);
    if (cmp < 0) {
        root->left = bstDelete(root->left, username);
    } else if (cmp > 0) {
        root->right = bstDelete(root->right, username);
    } else if (root->left == NULL || root->right == NULL) {
        child = (root->left != NULL) ? root->left : root->right;
        free(root);
        return child;
    } else {
        successor = findMin(root->right);
        copyText(root->username, successor->username, MAX_USERNAME_LEN);
        root->userId = successor->userId;
        root->right = bstDelete(root->right, successor->username);
    }
    return root;
}

void bstPreOrder(const BstNode *root)
{
    if (root == NULL) {
        return;
    }
    printf("%s  ", root->username);
    bstPreOrder(root->left);
    bstPreOrder(root->right);
}

void bstInOrder(const BstNode *root)
{
    if (root == NULL) {
        return;
    }
    bstInOrder(root->left);
    printf("%s  ", root->username);
    bstInOrder(root->right);
}

void bstPostOrder(const BstNode *root)
{
    if (root == NULL) {
        return;
    }
    bstPostOrder(root->left);
    bstPostOrder(root->right);
    printf("%s  ", root->username);
}

void bstFree(BstNode *root)
{
    if (root == NULL) {
        return;
    }
    bstFree(root->left);
    bstFree(root->right);
    free(root);
}
