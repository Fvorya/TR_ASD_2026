#ifndef FRIEND_H
#define FRIEND_H

#include "app.h"

/* Satu-satunya tempat yang mengubah graph pertemanan + friendCount */
int  makeFriends(AppContext *ctx, int idA, int idB);
int  breakFriends(AppContext *ctx, int idA, int idB);

void showMyProfile(const AppContext *ctx);
void showMyFriends(const AppContext *ctx);
void sendFriendRequest(AppContext *ctx);
void processFriendRequests(AppContext *ctx);
void removeFriend(AppContext *ctx);
void undoLastAction(AppContext *ctx);
void showActivityHistory(const AppContext *ctx);
int  countIncomingRequests(const AppContext *ctx);
void removeRequestsOfUser(AppContext *ctx, int userId);

#endif
