#ifndef SEARCHING_H
#define SEARCHING_H

#include "user.h"

/* Return indeks hasil, atau NO_USER jika tidak ditemukan */
int sequentialSearchByName(const User *arr, int n, const char *keyword, int startIndex); /* cocok sebagian, tanpa beda huruf besar/kecil */
int binarySearchByUsername(const User *arr, int n, const char *username);              /* arr harus terurut ascending by username */

#endif
