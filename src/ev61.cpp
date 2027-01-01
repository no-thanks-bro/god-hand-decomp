#include <new>

#include "cEvent.h"
#include "cObj.h"
#include "cSnd.h"
#include "cBgmData.h"
#include "ev61.h"
#include "objId.h"
#include "types.h"

static void event61BgmInit();
static void event61MoveObj(cObj *pObj, u8 no, int cut, f32 frame);

/* the men in the event 0x61 */
enum { HUMAN_NUM = 3 };

static bool HumanAlive[HUMAN_NUM] = {true, true, true};

void SetEv61HumanAlive(bool alive0, bool alive1, bool alive2) {
    HumanAlive[0] = alive0;
    HumanAlive[1] = alive1;
    HumanAlive[2] = alive2;
    Event.setBgmInitFunc(event61BgmInit);
}

/* the message and the music go by how many of them live */
static void event61BgmInit() {
    int num = 0;

    for (int i = 0; i < HUMAN_NUM; i++) {
        if (HumanAlive[i]) {
            num++;
        }
    }
    switch (num) {
    case 1:
        Event.setMessNo(0x1001);
        Snd.GetBgmData(1)->Load(1, "ev61_01");
        break;
    case 2:
        Event.setMessNo(0x1002);
        Snd.GetBgmData(1)->Load(1, "ev61_02");
        break;
    case 3:
        Event.setMessNo(0x1003);
        Snd.GetBgmData(1)->Load(1, "ev61_03");
        break;
    }
}

void event61Init() {
    Event.setExtraPlayMoveObj(event61MoveObj);
}

static void event61MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_ITEM_3DA:
            if (!HumanAlive[no]) {
                pObj->m_ModelFlag |= cObj::MODEL_SUSPEND | cModel::MODEL_NO_CLIP_OUT;
            }
            break;
        case OBJ_ID_EMA2:
            if (!HumanAlive[0]) {
                pObj->m_ModelFlag |= cObj::MODEL_SUSPEND | cModel::MODEL_NO_CLIP_OUT;
            }
            break;
        case OBJ_ID_EMA3:
            if (!HumanAlive[1]) {
                pObj->m_ModelFlag |= cObj::MODEL_SUSPEND | cModel::MODEL_NO_CLIP_OUT;
            }
            break;
        case OBJ_ID_EMA6:
            if (!HumanAlive[2]) {
                pObj->m_ModelFlag |= cObj::MODEL_SUSPEND | cModel::MODEL_NO_CLIP_OUT;
            }
            break;
        }
    }
}
