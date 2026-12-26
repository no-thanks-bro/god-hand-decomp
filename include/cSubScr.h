/* The sub screens: menu, map, shop and the others that stop the game. */
#ifndef CSUBSCR_H
#define CSUBSCR_H

/* The numbers of the screens: which is which is open but for the one that ends them all. */
enum eSubScrId {
    SUB_SCR_NONE = -1
};

/* GUESS: the names of both; what the screens share */
struct SUB_SCR_WORK {
    unsigned char field_0x000[0xEE8]; /* 0x000 */
    int field_0xee8;                  /* 0xEE8 */
};

struct SUB_SCR {
    bool isFirst() {
        if (m_pWork->field_0xee8 == 0) {
            return true;
        }
        return false;
    }

    SUB_SCR_WORK *m_pWork; /* 0x0 */
};

extern SUB_SCR SubScr;

#endif
