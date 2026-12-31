/* The base of the helpers for finding errors; nothing of it is left in the game. */
#ifndef DBCLASS_H
#define DBCLASS_H

class dbClass {
public:
    dbClass();
    virtual ~dbClass();
    /* GUESS: the names of these three */
    static void getDataPath(char *path, const char *name);
    static void getHostPath(char *path, const char *name);
    static void getDiscPath(char *path, const char *name);
    /* size 0x4 */
};

extern dbClass Debug;

#endif
