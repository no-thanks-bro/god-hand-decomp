#include <new>
#include <stdio.h>

/* Writes a number, or a star for one below zero, and a letter behind it; gives the length. GUESS: the game removed this function;
   known are only its three texts "%d", "*" and "%c" */
int writeMark(char *text, int value, char letter) {
    int length;
    if (value >= 0) {
        length = sprintf(text, "%d", value);
    } else {
        length = sprintf(text, "*");
    }
    return length + sprintf(text + length, "%c", letter);
}
