#ifndef USER_H
#define USER_H

#include "config.h"

/* Satu akun/pengguna. id == indeks di dalam UserList (0, 1, 2, ...) */
typedef struct {
    int  id;
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    char fullName[MAX_NAME_LEN];
    int  friendCount;
    int  isActive;    /* 0 jika akun sudah dihapus (id tetap dipakai agar tidak bergeser) */
} User;

/* Array dinamis berisi User (malloc/realloc/free) */
typedef struct {
    User *data;
    int   count;
    int   capacity;
} UserList;

void  userListInit(UserList *list);
int   userListAdd(UserList *list, const User *user);   /* return id baru, atau NO_USER */
User *userListGet(const UserList *list, int id);       /* NULL jika id salah / akun dihapus */
void  userListFree(UserList *list);

#endif
