#include <new>
#include <stdio.h>

#include "debugParam.h"

/* Shows the numbers for the tests. GUESS: the game removed this function; known are only its texts */
void printDebugParam() {
    if (DebugParam.m_TimeLimit) {
        printf("TIME LIMIT = %d [min]", DebugParam.m_TimeLimit);
    } else {
        printf("TIME LIMIT = unlimited");
    }
    printf("ELVIS VITAL = %d", DebugParam.m_Em50Hp);
}

/* Takes the time limit out of a word of the command line. GUESS: the game removed this function; known is only its text "limit=%d" */
void setDebugParam(const char *word) {
    int limit;
    if (sscanf(word, "limit=%d", &limit) == 1) {
        DebugParam.m_TimeLimit = limit;
    }
}
