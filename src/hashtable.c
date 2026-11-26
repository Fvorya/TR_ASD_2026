#include <stdlib.h>
#include <string.h>
#include "hashtable.h"

#define HASH_SEED        5381u
#define HASH_MULTIPLIER  33u

/* Fungsi hash djb2: hash = hash * 33 + karakter, lalu di-mod ukuran tabel. */
unsigned int hashFunction(const char *key)
{
    unsigned int hash = HASH_SEED;

    while (*key != '\0') {
        hash = hash * HASH_MULTIPLIER + (unsigned char)*key;
        key++;
    }
    return hash % HASH_TABLE_SIZE;
}

void hashTableInit(HashTable *table)
{
    int i;

    table->count = 0;
    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
}

/* Return 1 jika berhasil, 0 jika username sudah ada atau malloc gagal. */
int hashTableInsert(HashTable *table, const char *username, int userId)
{
    unsigned int index;
    HashNode *node;

    if (hashTableSearch(table, username) != NO_USER) {
        return 0;
    }

    node = (HashNode *)malloc(sizeof(HashNode));
    if (node == NULL) {
        return 0;
    }

    strncpy(node->username, username, MAX_USERNAME_LEN - 1);
    node->username[MAX_USERNAME_LEN - 1] = '\0';
    node->userId = userId;

    /* Collision: sisipkan di depan chain pada bucket yang sama. */
    index = hashFunction(username);
    node->next = table->buckets[index];
    table->buckets[index] = node;
    table->count++;
    return 1;
}

/* Return userId, atau NO_USER jika username tidak ada. */
int hashTableSearch(const HashTable *table, const char *username)
{
    const HashNode *current = table->buckets[hashFunction(username)];

    while (current != NULL) {
        if (strcmp(current->username, username) == 0) {
            return current->userId;
        }
        current = current->next;
    }
    return NO_USER;
}

/* Return 1 jika dihapus, 0 jika tidak ditemukan. */
int hashTableRemove(HashTable *table, const char *username)
{
    unsigned int index = hashFunction(username);
    HashNode *current = table->buckets[index];
    HashNode *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->username, username) == 0) {
            if (previous == NULL) {
                table->buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            table->count--;
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

void hashTableFree(HashTable *table)
{
    int i;
    HashNode *current;
    HashNode *next;

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        current = table->buckets[i];
        while (current != NULL) {
            next = current->next;
            free(current);
            current = next;
        }
        table->buckets[i] = NULL;
    }
    table->count = 0;
}

