#ifndef DBEFFERR_H
#define DBEFFERR_H

class espBase;

/* A helper for finding errors in the effects; nothing of it is left in the game but its virtual table. */
class dbEffErr {
public:
    virtual ~dbEffErr();
    /* size 0x4 */
};

/* An error in the data of an effect, with the type and the number of the effect. The text goes nowhere in this version. */
void printEffErr(espBase *pEsp, const char *format, ...);

#endif
