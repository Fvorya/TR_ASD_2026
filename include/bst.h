#ifndef BST_H
#define BST_H

#include "config.h"

/* BST dengan kunci username (urut alfabet saat in-order) */
typedef struct BstNode {
    char username[MAX_USERNAME_LEN];
    int  userId;
    struct BstNode *left;
    struct BstNode *right;
} BstNode;

BstNode *bstInsert(BstNode *root, const char *username, int userId);
BstNode *bstSearch(BstNode *root, const char *username);
BstNode *bstDelete(BstNode *root, const char *username);
void bstPreOrder(const BstNode *root);
void bstInOrder(const BstNode *root);
void bstPostOrder(const BstNode *root);
void bstFree(BstNode *root);

#endif
