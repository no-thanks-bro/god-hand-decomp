#include <new>
#include <stl_vector.h>

#include "file_31d6e8.h"
#include "stdio.h"
#include "string.h"

DEBUG_PARAM DebugParam;

/* Shows a line of words, one below the other. GUESS: the game removed this function; known are only its texts
   and that a container of the C++ library took its memory from here */
void printWords(char *line) {
    vector<char *> words;
    printf(">");
    for (char *word = strtok(line, " "); word; word = strtok(0, " ")) {
        words.push_back(word);
    }
    for (u32 i = 0; i < words.size(); i++) {
        printf("%s\n", words[i]);
    }
}
