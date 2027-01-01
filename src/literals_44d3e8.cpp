#include <new>
#include <stdio.h>

#include "types.h"

/* Writes a number, or a letter for it, or a star when there is none. GUESS: the game removed this function; known are only its
   three texts "%d", "*" and "%c" */
void printMark(char *text, int value) {
    if (value >= 0 && value < 10) {
        sprintf(text, "%d", value);
    } else if (value < 0) {
        sprintf(text, "*");
    } else {
        sprintf(text, "%c", 'A' + value - 10);
    }
}
