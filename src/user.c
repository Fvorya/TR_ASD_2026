#include <stdlib.h>
#include "user.h"

#define GROWTH_FACTOR 2

void userListInit(UserList *list)
{
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* Perbesar array dinamis jika penuh. Return 1 jika berhasil. */
static int userListGrow(UserList *list)
{
    int newCapacity = (list->capacity == 0) ? INITIAL_CAPACITY : list->capacity * GROWTH_FACTOR;
    User *newData = (User *)realloc(list->data, newCapacity * sizeof(User));

    if (newData == NULL) {
        return 0;
    }
    list->data = newData;
    list->capacity = newCapacity;
    return 1;
}

int userListAdd(UserList *list, const User *user)
{
    if (list->count >= MAX_USERS) {
        return NO_USER;
    }
    if (list->count == list->capacity && !userListGrow(list)) {
        return NO_USER;
    }
    list->data[list->count] = *user;
    list->data[list->count].id = list->count;
    list->count++;
    return list->count - 1;
}

User *userListGet(const UserList *list, int id)
{
    if (id < 0 || id >= list->count || !list->data[id].isActive) {
        return NULL;
    }
    return &list->data[id];
}

void userListFree(UserList *list)
{
    free(list->data);
    userListInit(list);
}
