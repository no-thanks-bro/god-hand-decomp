#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"

static void event7bQuit(int cut);

/* two things of the room are away in this event */
void event7bInit() {
    cOmBase *pObj = objbaseArray.SearchOM("k03");
    if (pObj) {
        pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    pObj = objbaseArray.SearchOM("tu06");
    if (pObj) {
        pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    Event.setExtraPlayQuit(event7bQuit);
}

static void event7bQuit(int cut) {
    cOmBase *pObj = objbaseArray.SearchOM("k03");
    if (pObj) {
        pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    pObj = objbaseArray.SearchOM("tu06");
    if (pObj) {
        pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
}
