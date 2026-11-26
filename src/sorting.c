#include <string.h>
#include "sorting.h"

/* Return > 0 jika a harus diletakkan SETELAH b */
static int compareUsers(const User *a, const User *b, SortKey key, SortOrder order)
{
    int result;

    if (key == SORT_BY_USERNAME) {
        result = strcmp(a->username, b->username);
    } else {
        result = a->friendCount - b->friendCount;
    }
    return (order == ORDER_ASCENDING) ? result : -result;
}

static void swapUsers(User *a, User *b)
{
    User temp = *a;
    *a = *b;
    *b = temp;
}

/* Bubble sort: tukar elemen bersebelahan yang urutannya salah */
void bubbleSortUsers(User *arr, int n, SortKey key, SortOrder order)
{
    int i, j, swapped;

    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (compareUsers(&arr[j], &arr[j + 1], key, order) > 0) {
                swapUsers(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/* Insertion sort: sisipkan tiap elemen ke posisi yang tepat di bagian kiri */
void insertionSortUsers(User *arr, int n, SortKey key, SortOrder order)
{
    int i, j;
    User current;

    for (i = 1; i < n; i++) {
        current = arr[i];
        j = i - 1;
        while (j >= 0 && compareUsers(&arr[j], &current, key, order) > 0) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = current;
    }
}
