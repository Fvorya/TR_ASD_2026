#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "config.h"

/* Node chaining: satu bucket = linked list (penanganan collision) */
typedef struct HashNode {
    char username[MAX_USERNAME_LEN];
    int  userId;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[HASH_TABLE_SIZE];
    int       count;
} HashTable;

unsigned int hashFunction(const char *key);          /* fungsi hash buatan sendiri */
void hashTableInit(HashTable *table);
int  hashTableInsert(HashTable *table, const char *username, int userId);
int  hashTableSearch(const HashTable *table, const char *username); /* userId / NO_USER */
int  hashTableRemove(HashTable *table, const char *username);
void hashTableFree(HashTable *table);

#endif
