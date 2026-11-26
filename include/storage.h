#ifndef STORAGE_H
#define STORAGE_H

#include "app.h"

void loadAll(AppContext *ctx);
void saveAll(const AppContext *ctx);
void saveUsers(const AppContext *ctx);
void saveFriendships(const AppContext *ctx);
void saveRequests(const AppContext *ctx);

#endif
