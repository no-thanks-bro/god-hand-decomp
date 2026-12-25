/* The test menu of the sound system. */
#ifndef SDE_TESTMENU_H
#define SDE_TESTMENU_H

/* GUESS: the name of this type */
struct sdeTestMenu {
    enum {
        KEY_L2 = 0x1,
        KEY_R2 = 0x2,
        KEY_L1 = 0x4,
        KEY_R1 = 0x8,
        KEY_TRIANGLE = 0x10,
        KEY_CIRCLE = 0x20,
        KEY_CROSS = 0x40,
        KEY_SQUARE = 0x80,
        KEY_ACTION = 0xF0, /* one of the four above */
        KEY_UP = 0x1000,
        KEY_RIGHT = 0x2000,
        KEY_DOWN = 0x4000,
        KEY_LEFT = 0x8000,
        KEY_ANALOG_RIGHT = 0x40000000, /* GUESS: a stick */
        KEY_ANALOG_LEFT = 0x80000000   /* GUESS: a stick */
    };

    int field_0x00;                /* 0x00 */
    unsigned char m_End;           /* 0x04: the test in work is finished */
    signed char m_Mode;            /* 0x05 */
    unsigned char field_0x06[0x26]; /* 0x06 */
    unsigned int m_KeyOn;          /* 0x2C: held down */
    unsigned int field_0x30;       /* 0x30 */
    unsigned int m_KeyTrg;         /* 0x34: pressed in this frame */
    unsigned int m_KeyRep;         /* 0x38: the same, repeated while held down */
};

extern "C" {
void SdeTestMenuInit();
}

#endif
