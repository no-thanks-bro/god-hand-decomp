/* The screens for saving and loading. */
#ifndef CSAVELOAD_H
#define CSAVELOAD_H

#include "types.h"
#include "cIDBase.h"

/* GUESS: the values; the memory card keeps one of them */
enum eSavePoint {
    SAVE_POINT_NONE = -1,
    SAVE_POINT_0,
    SAVE_POINT_1
};

class cSaveLoad {
public:
    enum eMode {
        MODE_NONE,
        MODE_1,
        MODE_LOAD,
        MODE_SAVE,
        MODE_LOADED,
        MODE_END
    };

    void systemInit();
    void init();
    void clear();
    int openSave(eSavePoint point); /* 1: it is open, or the game does not save now */
    int openLoad();
    void move();
    void debugMove(); /* GUESS: the name; it is empty */
    void moveLoad();
    void loadStart();
    void loadWait();
    void moveSave();
    void saveStart();
    void saveWait();
    void moveLoaded();
    void moveEnd();
    int isOpenOk();
    void setStopFlag2();
    void resetStopFlag2();
    void setStopFlag();
    void resetStopFlag();

    void setMode(s8 mode, s8 step) {
        m_Mode = mode;
        m_Step = step;
        m_StepSub = 0;
        m_StepSub2 = 0;
    }
    void startMode(const int &mode) { setMode(mode, 0); } /* GUESS: the name; from its first step on */

    s8 m_Mode;           /* 0x00 eMode */
    s8 m_Step;           /* 0x01 */
    s8 m_StepSub;        /* 0x02: GUESS: the names of these two; setMode() clears them, nothing uses them */
    s8 m_StepSub2;       /* 0x03 */
    u16 field_0x04;      /* 0x04 */
    u8 field_0x06;       /* 0x06 */
    u8 field_0x07;       /* 0x07 */
    u8 field_0x08;       /* 0x08 */
    u8 field_0x09;       /* 0x09 */
    u8 field_0x0a;       /* 0x0A */
    u8 field_0x0b;       /* 0x0B */
    u8 m_IsLoaded;       /* 0x0C a game was loaded: the player goes through the door into it */
    u8 field_0x0d;       /* 0x0D */
    u8 field_0x0e[0x12]; /* 0x0E */
    cIDBase m_Id;        /* 0x20 */
    u32 m_StopFlag2;     /* 0x70 what Sys had before the screen */
    u32 m_StopFlag[2];   /* 0x74 */
};
extern cSaveLoad *SaveLoad;

#endif
