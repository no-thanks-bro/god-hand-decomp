#include <new>

#include "cCoreSave.h"
#include "cEvent.h"
#include "cObj.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"

/* What the program does in some events beside the player of the events. An Init function stands in the table of
   cEventConfig with the number of its event. */
enum {
    LAYER_30 = 30,
    LAYER_31 = 31
};

static void event21MoveObj(cObj *pObj, u8 no, int cut, f32 frame);
static void event32Move(int cut, f32 frame);
static void event33Move(int cut, f32 frame);
static void event33MoveObj(cObj *pObj, u8 no, int cut, f32 frame);

void event21Init() {
    Event.setExtraPlayMoveObj(event21MoveObj);
}

inline bool isKarateClothes(u8 costume) { return costume == COSTUME_KARATE || costume == COSTUME_KARATE_END; } /* GUESS: the name */

/* one thing is not there with the karate clothes of the player */
static void event21MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        u16 id = pObj->m_Id;
        int costume = CoreSave.getCostumeNo();
        if (id == OBJ_ID_EL03 && isKarateClothes(costume)) {
            pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
}

void event32Init() {
    Event.setExtraPlayMove(event32Move);
}

static void event32Move(int cut, f32 frame) {
    if (frame == 0.0f && (cut == 0 || cut == 4)) {
        displayScrollLayer(LAYER_30, false);
        displayScrollLayer(LAYER_31, false);
    }
}

void event33Init() {
    Event.setExtraPlayMove(event33Move);
    Event.setExtraPlayMoveObj(event33MoveObj);
}

static void event33Move(int cut, f32 frame) {
    switch (cut) {
    case 0:
        if (frame == 0.0f) {
            displayScrollLayer(LAYER_30, false);
            displayScrollLayer(LAYER_31, false);
        }
        break;
    case 13:
        if (frame == 101.0f) {
            displayScrollLayer(LAYER_30, false);
            displayScrollLayer(LAYER_31, false);
        }
        break;
    }
}

/* which of their hands the people have */
static void event33MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_EL00:
            pObj->setMeshDisplay("RH_00", true);
            pObj->setMeshDisplay("z_GH_00", true);
            pObj->setMeshDisplay("RH_01", false);
            if (cut >= 11) {
                pObj->setMeshDisplay("RH_00", false);
                pObj->setMeshDisplay("z_GH_00", false);
                pObj->setMeshDisplay("RH_01", true);
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
            }
            break;
        case OBJ_ID_EL02:
            pObj->setMeshDisplay("RH_00", true);
            pObj->setMeshDisplay("RH_01", false);
            if (cut >= 11) {
                pObj->setMeshDisplay("RH_00", false);
                pObj->setMeshDisplay("RH_01", true);
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
            }
            break;
        case OBJ_ID_EL25:
            if (cut < 2) {
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
                pObj->setMeshDisplay("LH_02", false);
            } else {
                pObj->setMeshDisplay("LH_00", true);
                pObj->setMeshDisplay("LH_01", false);
                pObj->setMeshDisplay("LH_02", false);
            }
            if (cut >= 8) {
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", false);
                pObj->setMeshDisplay("LH_02", true);
            }
            break;
        case OBJ_ID_EL26:
            pObj->setMeshDisplay("z_10", false);
            pObj->setMeshDisplay("z_05", false);
            break;
        case OBJ_ID_EL27:
            if (cut < 2) {
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
            } else {
                pObj->setMeshDisplay("LH_00", true);
                pObj->setMeshDisplay("LH_01", false);
            }
            if (cut >= 8) {
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", false);
            }
            break;
        }
    }
}
