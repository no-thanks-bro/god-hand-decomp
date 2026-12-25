#ifndef CEM00_H
#define CEM00_H

#include "types.h"
#include "cEmBase.h"

/* how an enemy goes to a place; the names are not known yet */
enum EM00_GOTO_TYPE {
    EM00_GOTO_0,
    EM00_GOTO_1,
    EM00_GOTO_2,
    EM00_GOTO_3,
    EM00_GOTO_4,
    EM00_GOTO_6 = 6,
    EM00_GOTO_9 = 9,
    EM00_GOTO_10,
    EM00_GOTO_11,
    EM00_GOTO_12,
    EM00_GOTO_15 = 15
};

/* an enemy that fights like a man; only what other files use so far */
class cEm00 : public cEmBase {
public:
    void offSunglass(bool a);
    void setEm65Separate();
    void setR302Switch(); /* he goes to the switch of the gates in the room r302 */
    int ckBananaDance();
    bool isClothWind(); /* GUESS: the name; for the kind OBJ_ID_EM11 only: cEm12 blows its cloth up */

    u8 field_0x670[0x1310]; /* 0x670 */
    /* size 0x1980 */
};

#endif
