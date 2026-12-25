/* r043, whole file: R043Move and the task of the battle match; R043Init looks equal by eye but cannot be compared: the list of functions cuts it at 0x1b4 (it is 68 bytes, 0x1a0 to 0x1e4). Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/.
   Matches complete with -fbyte-bool (process/leads/byte_bool.md). */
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


static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_pList; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(em->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && em->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}
