#ifndef DBEFFERR_H
#define DBEFFERR_H

class espBase;

/* An error in the data of an effect, with the type and the number of the effect. The text goes nowhere in this version. */
void printEffErr(espBase *pEsp, const char *format, ...);

#endif
