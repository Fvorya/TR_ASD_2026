#ifndef SORTING_H
#define SORTING_H

#include "user.h"

typedef enum { ORDER_ASCENDING, ORDER_DESCENDING } SortOrder;
typedef enum { SORT_BY_USERNAME, SORT_BY_FRIEND_COUNT } SortKey;

void bubbleSortUsers(User *arr, int n, SortKey key, SortOrder order);
void insertionSortUsers(User *arr, int n, SortKey key, SortOrder order);

#endif
