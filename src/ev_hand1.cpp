#include <new>

#include "cCoreSave.h"
#include "cEvent.h"
#include "cObj.h"
#include "objId.h"
#include "types.h"

static void event01MoveObj(cObj *pObj, u8 no, int cut, f32 frame);
static void event02MoveObj(cObj *pObj, u8 no, int cut, f32 frame);

void event01Init() {
    Event.setExtraPlayMoveObj(event01MoveObj);
}

/* one thing is there only with the first of the player's clothes */
static void event01MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        u16 id = pObj->m_Id;
        int costume = CoreSave.getCostumeNo();
        if (id == OBJ_ID_EL67 && costume != COSTUME_ORIGINAL) {
            pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
}

void event02Init() {
    Event.setExtraPlayMoveObj(event02MoveObj);
}

/* which of their right hands two people have */
static void event02MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_EL05:
            if (cut >= 16) {
                pObj->setMeshDisplay("RH_00", false);
                pObj->setMeshDisplay("RH_01", true);
            }
            break;
        case OBJ_ID_EL07:
            if (cut >= 16) {
                pObj->setMeshDisplay("RH_00", false);
            }
            break;
        }
    }
}
