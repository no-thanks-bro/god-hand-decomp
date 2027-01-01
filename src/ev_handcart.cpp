#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"

enum { LAYER_22 = 22 };

static void event5eMove(int cut, f32 frame);
static void event60Quit(int cut);

void event5eInit() {
    Event.setExtraPlayMove(event5eMove);
}

static void event5eMove(int cut, f32 frame) {
    if (cut == 3) {
        displayScrollLayer(LAYER_22, false);
    } else {
        displayScrollLayer(LAYER_22, true);
    }
}

/* the handcart is away in this event */
void event60Init() {
    cOmBase *pCart = objbaseArray.SearchOM("Handcart");
    if (pCart) {
        pCart->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    Event.setExtraPlayQuit(event60Quit);
}

static void event60Quit(int cut) {
    cOmBase *pCart = objbaseArray.SearchOM("Handcart");
    if (pCart) {
        pCart->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
}
