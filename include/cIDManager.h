/* The two-dimensional parts of the screen: their files and textures. */
#ifndef CIDMANAGER_H
#define CIDMANAGER_H

class cIDManager {
public:
    /* language -1: the one that is set */
    void getLocalFileName(char *path, char *name, signed char language);
};

extern cIDManager *IDManager;

#endif
