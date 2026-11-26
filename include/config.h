#ifndef CONFIG_H
#define CONFIG_H

/* Batas dan ukuran */
#define MAX_USERS            100
#define MAX_USERNAME_LEN     32
#define MAX_PASSWORD_LEN     32
#define MAX_NAME_LEN         50
#define MIN_PASSWORD_LEN     4
#define MAX_LINE_LEN         256
#define INITIAL_CAPACITY     10
#define HASH_TABLE_SIZE      101   /* bilangan prima agar sebaran hash merata */
#define NO_USER              (-1)  /* penanda belum login / tidak ditemukan */

/* Lokasi berkas database */
#define USERS_FILE           "data/users.txt"
#define FRIENDSHIPS_FILE     "data/friendships.txt"
#define REQUESTS_FILE        "data/requests.txt"

#endif
