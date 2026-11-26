#ifndef AUTH_H
#define AUTH_H

#include "app.h"

int  registerUser(AppContext *ctx, const char *username, const char *password, const char *fullName); /* 1 = berhasil */
int  loginUser(AppContext *ctx, const char *username, const char *password);                         /* 1 = berhasil */
void logoutUser(AppContext *ctx);
void deleteCurrentAccount(AppContext *ctx);

#endif
