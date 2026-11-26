#include <string.h>
#include <ctype.h>
#include "searching.h"

/* Cek apakah keyword ada di dalam text (huruf besar/kecil dianggap sama) */
static int containsIgnoreCase(const char *text, const char *keyword)
{
    int i, j;

    for (i = 0; text[i] != '\0'; i++) {
        j = 0;
        while (keyword[j] != '\0' && text[i + j] != '\0' &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)keyword[j])) {
            j++;
        }
        if (keyword[j] == '\0') {
            return 1;
        }
    }
    return 0;
}

/* Sequential search: periksa satu per satu mulai dari startIndex */
int sequentialSearchByName(const User *arr, int n, const char *keyword, int startIndex)
{
    int i;

    for (i = startIndex; i < n; i++) {
        if (containsIgnoreCase(arr[i].fullName, keyword)) {
            return i;
        }
    }
    return NO_USER;
}

/* Binary search: bagi dua rentang pencarian setiap langkah */
int binarySearchByUsername(const User *arr, int n, const char *username)
{
    int low = 0;
    int high = n - 1;
    int mid, cmp;

    while (low <= high) {
        mid = low + (high - low) / 2;
        cmp = strcmp(username, arr[mid].username);
        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return NO_USER;
}
