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
        SET_FLAG_OM7F = 0x100, /* with this weapon in the hand */
        SET_FLAG_OM69 = 0x200  /* with this weapon */
    };
    enum {
        KIND_PL01 = 0x2FF /* in m_EmKind: a body without an eObjId, with an object pl01 on it */
    };
    enum {
        PEN_NUM = 44 /* of m_pPen */
    };
    /* m_Rno2 */
    enum {
        R2_START,
        R2_MOTION
    };
    /* places in m_pData. GUESS: the names */
    enum {
        /* other textures for the model of another kind, by the kind that comes of it */
        DATA_TEX_EXCHANGE_EM27 = 1,
        DATA_TEX_EXCHANGE_EM28 = 2,
        DATA_TEX_EXCHANGE_EM29 = 3,
        DATA_TEX_EXCHANGE_EM2A = 4,
        DATA_TEX_EXCHANGE_EM2B = 5,
        DATA_TEX_EXCHANGE_EM2C = 6,
        DATA_TEX_EXCHANGE_EM71 = 7,
        DATA_TEX_EXCHANGE_EM4A = 9,
        DATA_TEX_EXCHANGE_EM2F = 10,
        DATA_TEX_EXCHANGE_EM4B = 11,
        DATA_TEX_EXCHANGE_EM2E = 12,
        DATA_TEX_EXCHANGE_EM4C = 13,
        DATA_TEX_EXCHANGE_EM2D = 14,
        DATA_TEX_EXCHANGE_EM4D = 15,
        DATA_TEX_EXCHANGE_EM43 = 16,
        DATA_TEX_EXCHANGE_EM4E = 18,
        /* the files of objects that it carries */
        DATA_EM57 = 22,
        DATA_EM53 = 23,
        DATA_OM69 = 24,
        DATA_OM6F = 25, /* and OM7A */
        DATA_EM7A = 27,
        DATA_OM6C = 28,
        DATA_OM70 = 29,
        DATA_OM7F = 30,
        DATA_MOTION = 32, /* the first of its 27 motions, m_Set.m_AppPattern is added */
        /* the textures and the model of each kind */
        DATA_TEX_EM40 = 59,
        DATA_MODEL_EM40,
        DATA_TEX_EM49,
        DATA_MODEL_EM49,
        DATA_TEX_EM07,
        DATA_MODEL_EM07,
        DATA_TEX_EM75,
        DATA_MODEL_EM75,
        DATA_TEX_EM0D,
        DATA_MODEL_EM0D,
        DATA_TEX_EM1D,
        DATA_MODEL_EM1D,
        DATA_TEX_EMA2,
        DATA_MODEL_EMA2,
        DATA_TEX_EM16,
        DATA_MODEL_EM16,
        DATA_TEX_EM42,
        DATA_MODEL_EM42,
        DATA_TEX_EM46,
        DATA_MODEL_EM46,
        DATA_TEX_EM1B,
        DATA_MODEL_EM1B,
        DATA_TEX_EM0F,
        DATA_MODEL_EM0F,
        DATA_TEX_EMA7,
        DATA_MODEL_EMA7,
        DATA_TEX_EM04,
        DATA_MODEL_EM04,
        DATA_TEX_EM1E,
        DATA_MODEL_EM1E,
        DATA_TEX_EM1A,
        DATA_MODEL_EM1A,
        DATA_TEX_EM45,
        DATA_MODEL_EM45,
        DATA_TEX_EM78,
        DATA_MODEL_EM78,
        DATA_TEX_EM79,
        DATA_MODEL_EM79,
        DATA_TEX_EM41,
        DATA_MODEL_EM41,
        DATA_TEX_EMA5,
        DATA_MODEL_EMA5,
        DATA_TEX_EM1C,
        DATA_MODEL_EM1C,
        DATA_TEX_EM08,
        DATA_MODEL_EM08,
        DATA_TEX_EM0B,
        DATA_MODEL_EM0B,
        DATA_TEX_EM14,
        DATA_MODEL_EM14,
        DATA_TEX_EM15,
        DATA_MODEL_EM15,
        DATA_TEX_EM70,
        DATA_MODEL_EM70,
        DATA_TEX_EM74,
        DATA_MODEL_EM74,
        DATA_TEX_EM09,
        DATA_MODEL_EM09,
        DATA_TEX_EM1F,
        DATA_MODEL_EM1F,
        DATA_TEX_EM13,
        DATA_MODEL_EM13,
        DATA_TEX_EM17,
        DATA_MODEL_EM17,
        DATA_TEX_EM0E,
        DATA_MODEL_EM0E,
        DATA_TEX_EM50,
        DATA_MODEL_EM50,
        DATA_TEX_EM52,
        DATA_MODEL_EM52,
        DATA_TEX_EM54,
        DATA_MODEL_EM54,
        DATA_TEX_EM56,
        DATA_MODEL_EM56,
        DATA_TEX_PL01,
        DATA_MODEL_PL01
    };
    /* the joints. GUESS: the names; a mirrored motion holds a weapon in the other hand */
    enum {
        PARTS_CHEST = 2,
        PARTS_HEAD = 4,
        PARTS_HAND_L = 10,
        PARTS_HAND_R = 16,
        PARTS_WAIST = 17, /* where the legs begin */
        PARTS_HANG = 29,  /* moveHang */
        PARTS_EM23_HAND_R = 12, /* OBJ_ID_EM23 has other joints */
        PARTS_EM23_HAND_L = 18
    };
    /* attachWeapon, as in cEm00. GUESS: the names */
    enum {
        PLACE_BOOMERANG_BACK, /* OBJ_ID_OM67 */
        PLACE_BOOMERANG_HAND,
        PLACE_HAT_HEAD,       /* OBJ_ID_OM6C, OBJ_ID_OM70 */
        PLACE_HAT_HAND,
        PLACE_HEAD,
        PLACE_CHEST,
        PLACE_HEAD_2,
        PLACE_CHEST_2,
        PLACE_BACK,
        PLACE_HAND,
        PLACE_OM7F_HAND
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
    PEN_INFO *m_pPen;           /* 0x1630: PEN_NUM, by the number of the joint; 0 for a kind without cloth */
    cOmWeapon *m_pWeapon;       /* 0x1634: in the hand */
    cOmWeapon *m_pWeapon2[2];   /* 0x1638: one in each hand */
    cOmWeapon *m_pWeaponBack;   /* 0x1640: on the back or the head, or OBJ_ID_OM7F in the hand */
    cOmWeapon *m_pWeaponBody;   /* 0x1644 */
    cOmWeapon *m_pWeaponLoop;   /* 0x1648: OBJ_ID_OM69 */
    cEm7a *m_pEm7a;             /* 0x164C */
    cEm53 *m_pEm53;             /* 0x1650 */
    cEm57 *m_pEm57;             /* 0x1654 */
    pl01 *m_pPl01;              /* 0x1658 */
    /* size 0x1660 */
};

#endif
