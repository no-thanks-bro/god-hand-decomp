/* Files of the ADX library: the functions that the game uses. */
#ifndef ADXF_H
#define ADXF_H

typedef void *ADXF;

enum {
    ADXF_STAT_READEND = 3
};

/* GUESS: what the functions without a name do; each locks and calls the one of the library that is named */
extern "C" {
ADXF func_00323918(int patid, int fid);                 /* ADXF_OpenAfs */
int func_00323E80(ADXF adxf, int nsct, void *buf);      /* ADXF_ReadNw */
int func_003244C8(ADXF adxf);                           /* ADXF_GetStat */
}

#endif
