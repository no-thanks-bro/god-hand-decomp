/* The button at the edge of the screen that says what the player can do here. */
#ifndef CACTIONBUTTON_H
#define CACTIONBUTTON_H

#include "types.h"
#include "cSceAtManager.h"

/* which button; the names are not known yet */
enum eActBtnType {
    ACT_BTN_TYPE_0,
    ACT_BTN_TYPE_18 = 18
};

/* what is done with the function */
enum eActFunc {
    ACT_FUNC_CALL,   /* it is called */
    ACT_FUNC_TASK,   /* it runs as a task of the room */
    ACT_FUNC_SCE_AT, /* it is a cSceAtUnit */
    ACT_FUNC_COMMAND /* it is a list of buttons */
};

/* only what other files use so far */
/* one button that is shown now */
class cActionButtonUnit {
public:
    void setExit();
    void setOk();
};

class cActionButton {
public:
    void roomInit();
    void set(eScePriority priority, eActType act, eActBtnType btn, void *func, void *arg, eActFunc kind);
};

extern cActionButton g_ActBtn;

#endif
