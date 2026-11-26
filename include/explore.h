#ifndef EXPLORE_H
#define EXPLORE_H

#include "app.h"

void sortUsersMenu(const AppContext *ctx);       /* Topik 3 */
void searchUsersMenu(const AppContext *ctx);     /* Topik 5 */
void directoryMenu(const AppContext *ctx);       /* Topik 7 */
void recommendFriends(const AppContext *ctx);    /* Topik 8: BFS */
void exploreNetwork(const AppContext *ctx);      /* Topik 8: DFS */

#endif
