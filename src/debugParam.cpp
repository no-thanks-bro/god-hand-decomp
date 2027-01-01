#include <stl_vector.h>

#include "debugParam.h"
#include "stdio.h"
#include "string.h"

DEBUG_PARAM DebugParam;

/* Shows a line of words, one below the other. GUESS: nothing calls this function, all that is left of it in the game are its texts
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
