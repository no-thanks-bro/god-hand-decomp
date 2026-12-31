#include <new>
#include <stl_alloc.h>

#include "file_31d6e8.h"
#include "include_asm.h"
#include "stdio.h"
#include "string.h"

DEBUG_PARAM DebugParam;

/* Shows a line of words, one below the other. GUESS: the game removed this function; known are only its texts */
void printWords(char *line) {
    printf(">");
    for (char *word = strtok(line, " "); word; word = strtok(0, " ")) {
        printf("%s\n", word);
    }
}

/* GUESS: the removed functions of this file used a class of the C++ library that takes its memory from here */
template class __malloc_alloc_template<0>;
template class __default_alloc_template<false, 0>;

INCLUDE_DATA
