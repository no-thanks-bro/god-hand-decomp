/* A group of two-dimensional parts that are moved and drawn together. */
#ifndef CIDBASE_H
#define CIDBASE_H

#include "types.h"
#include "cScrSpriteDraw.h"
#include "cIDManager.h"
#include "vec.h"

class cIDBase {
public:
    cIDBase();
    void clear();                                    /* GUESS: the name */
    int initialize(eIdData data, eIdNo no);          /* 0: the file has no such group */
    int setPackedMessData(eIdData data, eIdNo no);
    int release();
    int setWorkFromData(unsigned int *pData);
    /* GUESS: the names of all functions from here on that a comment does not describe otherwise */
    void initWork(cIDParam *pParam, int num);
    void setParam(cIDParam *pParam, cIDWork *pWork);
    void resetWork(int no);                          /* GUESS: the name. The part is as its file describes it */
    cIDWork *getIDWork(int no);                      /* one that is never drawn if there is none */
    void setDispFamily(int no, bool isDisp);         /* with all parents and children */
    void setParent();                                /* each part finds the one it hangs on */
    void setDispParent(cIDWork *pWork, bool isDisp);
    void setDispChild(cIDWork *pWork, bool isDisp);
    void calcDisp();                                 /* where the parts are, with all that comes from the parents */
    void move();
    void addAnimCount();                             /* GUESS: the name. All animations go on by one frame */
    void trans();
    void transSprite(cScrSpriteDraw *pDraw, cIDWork *pWork);
    void transNumber(cScrSpriteDraw *pDraw, cIDWork *pWork);
    void transMessage(cIDWork *pWork);
    void transMessageWindow(cIDWork *pWork);
    void transBoard(cIDWork *pWork);
    void setMessageFont(u8 no);
    void resetAnim();
    void restartAnim();
    void restartWorkAnim(cIDWork *pWork, u16 isEnd); /* GUESS: the name. Only this part and its children; isEnd: they stand at the end */
    void setTexAnim(cIDWork *pWork);                 /* GUESS: the names of these five. The animation begins */
    void setPosAnim(cIDWork *pWork);
    void setScaleAnim(cIDWork *pWork);
    void setRotAnim(cIDWork *pWork);
    void setColorAnim(cIDWork *pWork);
    void moveTex(cIDWork *pWork);
    void movePos(cIDWork *pWork);
    void moveScale(cIDWork *pWork);
    void moveRot(cIDWork *pWork);
    void moveColor(cIDWork *pWork);
    int searchKey(s16 frame, int num, cIDKey *pKey); /* the last one before the frame, -1: none */
    f32 getKeyRate(s16 frame, int no, cIDKey *pKey); /* from this key, 0, to the next one, 1 */
    f32 getKeyValue(s16 frame, int num, cIDKey *pKey);
    int getPosCurve(f32 *pX, f32 *pY, cIDWork *pWork, f32 rate); /* rate: the part of the way; 0: there is no place */
    int getPosLine(f32 *pX, f32 *pY, cIDWork *pWork, f32 rate);
    /* GUESS: the names of these eight */
    void setAnim(int isAnim) { m_IsAnim = isAnim; }
    void setScale(f32 scale) { m_Scale = scale; }
    void startAnim() {
        restartAnim();
        m_IsAnim = 1;
    }
    void showFamily(int no) { getIDWork(no)->showFamily(); }
    void hideFamily(int no) { getIDWork(no)->hideFamily(); }
    void setDisp(int no, bool isDisp) { getIDWork(no)->setHideFamily(!isDisp); } /* GUESS: the name */
    void setWorldPos(cVec pos) { m_WorldPos = pos; }
    void setOffset(cVec offset) { m_Offset = offset; }
    void setOtNo(int no) { m_OtNo = no; }

    cIDParam *m_pParam;  /* 0x00 how the file describes the parts */
    cIDWork *m_pWork;    /* 0x04 */
    u32 *m_pMessData;    /* 0x08 the texts of the group, 0: the common ones */
    int m_WorkNum;       /* 0x0C */
    eIdNo m_No;          /* 0x10 */
    eIdData m_Data;      /* 0x14 */
    u8 m_IsStop;         /* 0x18 move() does nothing */
    u8 m_IsHide;         /* 0x19 trans() does nothing */
    s16 m_AnimCount;     /* 0x1A */
    u8 m_IsAnim;         /* 0x1C */
    u8 field_0x1d;       /* 0x1D */
    u8 field_0x1e;       /* 0x1E */
    cVec m_WorldPos;     /* 0x20 GUESS: the place in the room where the group stands */
    cVec m_Offset;       /* 0x30 GUESS: from there, in the picture */
    f32 m_Scale;         /* 0x40 GUESS */
    s16 m_OtNo;          /* 0x44 GUESS: like cModel::field_0x2ac, which goes into it */
    u8 m_OtType;         /* 0x46 */
    /* size 0x50 */
};

#endif
