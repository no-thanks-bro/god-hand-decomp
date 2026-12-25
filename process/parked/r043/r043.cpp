/* r043, whole file: R043Move and the task of the battle match; R043Init looks equal by eye but cannot be compared: the list of functions cuts it at 0x1b4 (it is 68 bytes, 0x1a0 to 0x1e4). Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/.
   getEmNum: 76%. Same cause as in r6xx (process/parked/r6xx): the game keeps the result of `slti` in a second register (slti v0; daddu a1,v0; andi v0,a1,0xff), ours drops the copy.
   The rest is right when the last test is an inline function of its own with bool: `!em->checkDeadFlag()` as a value gives the `xori`, so checkDeadFlag returns bool, not int.
   Excluded: about 500 forms of the range test: bool, u8, int, u32, s64 as result, int, u16, s16, u32, eObjId, const u16 & as parameter, two returns, three returns, ?:, &&, a local, case range, one or two nested inline functions. */
/* getEmNum, the test of the number of the enemy: the game has `lhu id; slti v0,id,0x200; bnez; r = 0; slti v0,id,0x300; r = v0; andi v0,r,0xff`; r is 0 before the test
   (cEmBase 0x28ec60 has it far in front of the branch). Nearest form (all but the two `andi`): `u8 isEm(int id) { u8 r = 0; if (id >= 0x200) { u8 q = id < 0x300; r = q; } return r; }`;
   with s8 or int as result the `andi` is there and the copy is gone. About 20,000 forms were compiled (two returns, ?:, &&, nested inline functions, all integer types): none has both.
   Next idea: write the same test in cEmBase (0x28ec60, once, 0x2a0 to 0x2ff) or cEmSetParam first, where it stands alone.
*/
#include <new>

#include "cObj.h"
#include "cScenario.h"
#include "types.h"

/* stand-ins: begin */
class cEmBase : public cObj { public: bool checkDeadFlag(); };
class cEm00 : public cEmBase { public: void setEm65Separate(); };
struct EM_NODE { int field_0x00; EM_NODE *m_pNext; cEmBase *m_pEm; };
class cEmManage {
public:
    cEm00 *GetEm(u8 no);
    u8 field_0x000[0x500];
    EM_NODE *m_pList;
    u8 field_0x504[0xB1];
    u8 field_0x5b5;
};
extern cEmManage g_EmManage;
/* stand-ins: end */

class cR043 {
};

static cR043 *pRoom;

static void taskBattle();
static int getEmNum();

void R043Init() {
    pRoom = new cR043;
    Sce()->taskExec(taskBattle, -1);
}

void R043Move() {
}

static void taskBattle() {
    Sce()->sleep(1);
    while (getEmNum()) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    while (getEmNum()) {
        Sce()->sleep(1);
    }
    Sce()->endExtraGame();
    Sce()->exit();
}

static inline u8 isEmId(int id) {
    if (id < 0x200) {
        return 0;
    }
    return id < 0x300;
}

static inline u8 isDevilId(int id) {
    if (id < 0x2a0) {
        return 0;
    }
    return id < 0x300;
}

static inline bool isAlive(cEmBase *em) {
    return !em->checkDeadFlag();
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_pList; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isEmId(em->m_Id) && !isDevilId(em->m_Id) && isAlive(em)) {
            num++;
        }
    }
    return num;
}
