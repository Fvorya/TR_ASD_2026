#ifndef UTILS_H
#define UTILS_H

/* Input aman: tidak crash, tidak infinite loop */
int  readInt(const char *prompt, int min, int max);
void readString(const char *prompt, char *buffer, int size);
int  isBlank(const char *text);
int  isValidUsername(const char *text);
int  containsChar(const char *text, char ch);
void copyText(char *dest, const char *src, int size);
void pauseAndClear(void);   /* tunggu tombol (getch) lalu bersihkan layar */

#endif
