/* The files of the ADX library: the functions that the game uses. */
#ifndef ADXF_H
#define ADXF_H

typedef void *ADXF;

enum {
    ADXF_STAT_STOP = 1,
    ADXF_STAT_READING = 2,
    ADXF_STAT_READEND = 3,
    ADXF_STAT_ERROR = 4
};

enum {
    ADXF_SEEK_SET = 0,
    ADXF_SEEK_CUR = 1,
    ADXF_SEEK_END = 2
};

/* the bytes that the library needs for an AFS file with n files */
#define ADXF_CALC_PTINFO_SIZE(n) ((((n) + 0x8E) / 2) * 4)

/* GUESS: the names of the three that load a partition or stop that, by their use */
extern "C" {
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *atr, void *ptinfo);
int func_003229D0(int ptid, const char *fname, void *atr, void *ptinfo);
int ADXF_LoadPartitionFromAfsNw(int ptid, int ptid2, int flid, void *ptinfo); /* an AFS file inside of another one */
void ADXF_StopPtLd(void);
int ADXF_GetPtStat(int ptid);
ADXF ADXF_Open(const char *fname, void *atr);
ADXF ADXF_OpenAfs(int ptid, int flid);
void ADXF_Close(ADXF adxf);
int ADXF_ReadNw(ADXF adxf, int nsct, void *buf);
int ADXF_StopNw(ADXF adxf);
int ADXF_Seek(ADXF adxf, int pos, int type);
int ADXF_GetFsizeSct(ADXF adxf);
int ADXF_GetStat(ADXF adxf);
int func_00329298(void); /* GUESS: 1 when the disc cannot be read */
}

#endif
