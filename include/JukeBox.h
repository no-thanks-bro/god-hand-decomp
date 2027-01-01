/* The jukebox of the casino: the player chooses the music. */
#ifndef JUKEBOX_H
#define JUKEBOX_H

#include "types.h"
#include "cIDBase.h"
#include "cSnd.h"

class JukeBox {
public:
    enum {
        PAGE_NUM = 4,
        LINE_NUM = 6,      /* pieces of music in one of the two columns */
        PAGE_BGM_NUM = 12
    };
    /* m_Rno0 */
    enum {
        MOVE_START = 0,
        MOVE_MAIN = 1,
        MOVE_END = 2
    };
    /* m_Rno1: where the cursor is */
    enum {
        CURSOR_PAGE = 0,
        CURSOR_BGM = 1,
        CURSOR_END = 2
    };

    JukeBox();
    int Initialize(); /* 0: its file is not good. GUESS: the names of all but Execute() */
    void Release();
    void Execute(); /* the task: until the player leaves the jukebox */
    void Move();
    void MoveStart();
    void MoveMain();
    void MoveEnd();
    void SelectPage();
    void SelectBgm();
    void SelectEnd();
    void DispPage();
    void DispBgm();
    void DispEnd();
    void PrevPage(); /* to the next page that is there, round */
    void NextPage();
    void SetDispStop(int isStop); /* nothing of the room is drawn */
    void SetMoveStop(int isStop); /* the room stands still */

    void setRno(u8 no0, u8 no1, u8 no2, u8 no3) {
        m_Rno0 = no0;
        m_Rno1 = no1;
        m_Rno2 = no2;
        m_Rno3 = no3;
    }
    void setRno1(u8 no1) {
        m_Rno1 = no1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }

    u8 m_Rno0;              /* 0x00 MOVE_... */
    u8 m_Rno1;              /* 0x01 CURSOR_... */
    u8 m_Rno2;              /* 0x02 */
    u8 m_Rno3;              /* 0x03 */
    u8 m_IsEnd;             /* 0x04 */
    u8 m_IsFade;            /* 0x05 the music before is fading out */
    int m_Wait;             /* 0x08 frames until the chosen music begins */
    int m_Page;             /* 0x0C */
    int m_IsOpen[PAGE_NUM]; /* 0x10 the page is there */
    int m_Cursor;           /* 0x20 */
    eBgmReqNo m_BgmNo;      /* 0x24 BGM_REQ_ROOM: nothing was chosen yet */
    cIDBase m_ID;           /* 0x30 */
    void *m_pFile;          /* 0x80 */
    /* size 0x90 */
};

#endif
