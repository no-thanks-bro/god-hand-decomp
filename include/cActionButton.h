/* The button at the edge of the screen that says what the player can do here. */
#ifndef CACTIONBUTTON_H
#define CACTIONBUTTON_H

#include "types.h"
#include "cSceAtManager.h"

/* which button; the names are not known yet */
enum eActBtnType {
    ACT_BTN_TYPE_0
};

/* what is done with the function */
enum eActFunc {
    ACT_FUNC_CALL, /* it is called */
    ACT_FUNC_TASK  /* it runs as a task of the room */
};

/* only what other files use so far */
class cActionButton {
public:
    void set(eScePriority priority, eActType act, eActBtnType btn, void *func, void *arg, eActFunc kind);
};

extern cActionButton g_ActBtn;

#endif
