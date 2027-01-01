/* A figure that looks like one of the enemies (m_Set.m_Kind) and plays one motion again and again; it neither fights nor is hit. */
#ifndef CEMA6_H
#define CEMA6_H

#include "types.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cObjBase.h"
#include "emCloth.h"
#include "vec.h"

class cEm53;
class cEm57;
class cEm7a;
class cOmWeapon;
class pl01;
struct MESH;

class cEma6 : public cEmBase {
public:
    /* m_Set.m_Flag */
    enum {
        SET_FLAG_HAND_R1 = 0x1, /* these four: SEQ_HAND_... from the beginning */
        SET_FLAG_HAND_R2 = 0x2,
        SET_FLAG_HAND_L1 = 0x4,
        SET_FLAG_HAND_L2 = 0x8,
        SET_FLAG_OM7F = 0x100, /* with this weapon on the back */
        SET_FLAG_OM69 = 0x200  /* with this weapon */
    };
    enum {
        DATA_MOTION = 32 /* place in m_pData: the first of its 27 motions, m_Set.m_AppPattern is added */
    };
    /* the joints that hold a weapon. GUESS: the names; a mirrored motion uses the other one */
    enum {
        PARTS_HAND_L = 10,
        PARTS_HAND_R = 16
    };
    /* what a motion marks in m_SeqFlag, as in cEm00. GUESS: the names */
    enum {
        SEQ_HAND_R1 = 0x40, /* these four choose the meshes of its hands: 1 and 2 of a side together are the number */
        SEQ_HAND_L1 = 0x80,
        SEQ_HAND_R2 = 0x4000,
        SEQ_HAND_L2 = 0x8000
    };
    cEma6();
    virtual ~cEma6();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    virtual bool isClip() const;
    virtual void vfunc_20();
    /* GUESS: the names of the functions that are not virtual */
    int initModel();
    void moveHang(); /* a part that hangs loosely */
    void initCloth();
    void releaseCloth();
    void moveCloth();
    void entryPartsData();
    cOmWeapon *createWeapon(eObjId id);
    void setWeapon(cOmWeapon *pWeapon, eObjId id);
    void holdWeapon(cOmWeapon *pWeapon, int other);
    void attachWeapon(cOmWeapon *pWeapon, int place);
    int isMirror() { /* GUESS: the name; the motion runs with left and right exchanged */
        if (m_MotionMode & MOTION_MIRROR) {
            return 1;
        }
        return 0;
    }
    void dispHands();

    GP_KAGE_WORK m_KageWork[2]; /* 0x670 */
    SET_EM_DATA m_Set;          /* 0x1510: field_0x30 = the number of the motion */
    MESH *m_pHandR[4];          /* 0x1550 */
    MESH *m_pHandL[4];          /* 0x1560 */
    MESH *m_pHead[3];           /* 0x1570 */
    u8 field_0x157c[0x4];       /* 0x157C */
    MESH *m_pBody;              /* 0x1580 */
    MESH *m_pNoseMesh;          /* 0x1584 */
    cVec m_HangPos;             /* 0x1590: where the end of the loose part is */
    f32 m_HangSpeed;            /* 0x15A0 */
    CLOTH_INFO m_Cloth;         /* 0x15B0 */
    PEN_INFO *m_pPen;           /* 0x1630: 44, by the number of the joint; 0 for a kind without cloth */
    cOmWeapon *m_pWeapon;       /* 0x1634: in the hand */
    cOmWeapon *m_pWeapon2[2];   /* 0x1638: one in each hand */
    cOmWeapon *m_pWeaponBack;   /* 0x1640 */
    cOmWeapon *m_pWeaponBody;   /* 0x1644 */
    cOmWeapon *m_pWeaponLoop;   /* 0x1648: OBJ_ID_OM69 */
    cEm7a *m_pEm7a;             /* 0x164C */
    cEm53 *m_pEm53;             /* 0x1650 */
    cEm57 *m_pEm57;             /* 0x1654 */
    pl01 *m_pPl01;              /* 0x1658 */
    /* size 0x1660 */
};

#endif
