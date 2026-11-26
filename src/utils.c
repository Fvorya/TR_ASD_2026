#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>
#include "config.h"
#include "utils.h"

#define CLEAR_SCREEN_COMMAND "cls"

/* Buang sisa karakter di baris input sampai '\n' (dipakai jika input terlalu panjang) */
static void clearInputLine(void)
{
    int ch = getchar();
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
}

/* Hapus '\n' / '\r' di akhir string. Return 1 jika baris lengkap (ada '\n'). */
static int stripNewline(char *text)
{
    int length = (int)strlen(text);
    int hadNewline = (length > 0 && text[length - 1] == '\n');

    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        length--;
        text[length] = '\0';
    }
    return hadNewline;
}

/* Baca angka dalam rentang [min, max]. Diulang sampai valid.
   Jika input habis (EOF), kembalikan min supaya program tidak infinite loop. */
int readInt(const char *prompt, int min, int max)
{
    char line[MAX_LINE_LEN];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return min;
        }
        if (!stripNewline(line) && !feof(stdin)) {
            clearInputLine();
        }

        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end != line && *end == '\0' && value >= min && value <= max) {
            return (int)value;
        }
        printf("Input tidak valid! Masukkan angka %d - %d.\n", min, max);
    }
}

/* Baca satu baris teks. Input yang terlalu panjang dikosongkan + diberi pesan. */
void readString(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    if (!stripNewline(buffer) && !feof(stdin)) {
        clearInputLine();
        printf("Input terlalu panjang (maksimal %d karakter).\n", size - 2);
        buffer[0] = '\0';
    }
}

int isBlank(const char *text)
{
    while (*text != '\0') {
        if (!isspace((unsigned char)*text)) {
            return 0;
        }
        text++;
    }
    return 1;
}

/* Username hanya boleh huruf, angka, dan underscore */
int isValidUsername(const char *text)
{
    while (*text != '\0') {
        if (!isalnum((unsigned char)*text) && *text != '_') {
            return 0;
        }
        text++;
    }
    return 1;
}

int containsChar(const char *text, char ch)
{
    return strchr(text, ch) != NULL;
}

/* strncpy yang selalu diakhiri '\0' */
void copyText(char *dest, const char *src, int size)
{
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

/* Beri waktu membaca hasil, lalu bersihkan layar agar terminal tidak penuh */
void pauseAndClear(void)
{
    printf("\nTekan sembarang tombol untuk melanjutkan...");
    getch();
    system(CLEAR_SCREEN_COMMAND);
}
