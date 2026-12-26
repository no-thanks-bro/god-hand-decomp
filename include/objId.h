/* The numbers of the objects, and the zero vector and unit matrix that everything uses. */
#ifndef OBJID_H
#define OBJID_H

#include "types.h"
#include "vec.h"

/* The kind of an object: the group in the upper byte, in the lower one the number that its class has in its name
   (cEm30, cOm56, cOl00). The same number names its data file ("om/om56.dat"). A class can make several kinds. */
enum eObjId {
    OBJ_ID_NONE = 0xFFFF, /* CreateObj: no second number; setDropItem: nothing falls out */

    OBJ_ID_PL = 0x100, /* the groups (cScenario::getObjIdFromStr) */
    OBJ_ID_EM = 0x200,
    OBJ_ID_OM = 0x300,
    OBJ_ID_OL = 0x400,
    OBJ_ID_EF = 0x500,
    OBJ_ID_EL = 0x600,

    OBJ_ID_DEVIL = 0x2A0, /* GUESS: the name; from here on the enemies are devils */

    /* enemies */
    OBJ_ID_EM11 = 0x211,
    OBJ_ID_EM30 = 0x230,
    OBJ_ID_EM31 = 0x231,
    OBJ_ID_EM32 = 0x232,
    OBJ_ID_EM3F = 0x23F,
    OBJ_ID_EM63 = 0x263,
    OBJ_ID_EM66 = 0x266,
    OBJ_ID_EM6B = 0x26B,
    OBJ_ID_EM6C = 0x26C,
    OBJ_ID_EMA2 = 0x2A2,
    OBJ_ID_EMA5 = 0x2A5,
    OBJ_ID_EMA6 = 0x2A6,
    OBJ_ID_EMAD = 0x2AD,

    /* objects */
    OBJ_ID_OM00 = 0x300,
    OBJ_ID_OM01 = 0x301,
    OBJ_ID_OM02 = 0x302,
    OBJ_ID_OM03 = 0x303,
    OBJ_ID_OM04 = 0x304,
    OBJ_ID_OM05 = 0x305,
    OBJ_ID_OM06 = 0x306,
    OBJ_ID_OM07 = 0x307,
    OBJ_ID_OM08 = 0x308,
    OBJ_ID_OM09 = 0x309,
    OBJ_ID_OM0A = 0x30A,
    OBJ_ID_OM0B = 0x30B,
    OBJ_ID_OM0C = 0x30C,
    OBJ_ID_OM0D = 0x30D,
    OBJ_ID_OM0E = 0x30E,
    OBJ_ID_OM0F = 0x30F,
    OBJ_ID_OM10 = 0x310,
    OBJ_ID_OM11 = 0x311,
    OBJ_ID_OM12 = 0x312,
    OBJ_ID_OM13 = 0x313,
    OBJ_ID_OM14 = 0x314,
    OBJ_ID_OM17 = 0x317,
    OBJ_ID_OM18 = 0x318,
    OBJ_ID_OM19 = 0x319,
    OBJ_ID_OM1A = 0x31A,
    OBJ_ID_OM1B = 0x31B,
    OBJ_ID_OM1C = 0x31C,
    OBJ_ID_OM1D = 0x31D,
    OBJ_ID_OM1E = 0x31E,
    OBJ_ID_OM1F = 0x31F,
    OBJ_ID_OM20 = 0x320,
    OBJ_ID_OM22 = 0x322,
    OBJ_ID_OM23 = 0x323,
    OBJ_ID_OM24 = 0x324,
    OBJ_ID_OM25 = 0x325,
    OBJ_ID_OM26 = 0x326,
    OBJ_ID_OM27 = 0x327,
    OBJ_ID_OM28 = 0x328,
    OBJ_ID_OM29 = 0x329,
    OBJ_ID_OM2A = 0x32A,
    OBJ_ID_OM2B = 0x32B,
    OBJ_ID_OM2C = 0x32C,
    OBJ_ID_OM2D = 0x32D,
    OBJ_ID_OM2E = 0x32E,
    OBJ_ID_OM2F = 0x32F,
    OBJ_ID_OM30 = 0x330,
    OBJ_ID_OM31 = 0x331,
    OBJ_ID_OM32 = 0x332,
    OBJ_ID_OM33 = 0x333,
    OBJ_ID_OM34 = 0x334,
    OBJ_ID_OM35 = 0x335,
    OBJ_ID_OM36 = 0x336,
    OBJ_ID_OM37 = 0x337,
    OBJ_ID_OM38 = 0x338,
    OBJ_ID_OM39 = 0x339,
    OBJ_ID_OM3A = 0x33A,
    OBJ_ID_OM3B = 0x33B,
    OBJ_ID_OM3C = 0x33C,
    OBJ_ID_OM3D = 0x33D,
    OBJ_ID_OM3E = 0x33E,
    OBJ_ID_OM3F = 0x33F,
    OBJ_ID_OM40 = 0x340,
    OBJ_ID_OM41 = 0x341,
    OBJ_ID_OM42 = 0x342,
    OBJ_ID_OM43 = 0x343,
    OBJ_ID_OM44 = 0x344,
    OBJ_ID_OM45 = 0x345,
    OBJ_ID_OM46 = 0x346,
    OBJ_ID_OM47 = 0x347,
    OBJ_ID_OM48 = 0x348,
    OBJ_ID_OM49 = 0x349,
    OBJ_ID_OM4F = 0x34F,
    OBJ_ID_OM50 = 0x350,
    OBJ_ID_OM51 = 0x351,
    OBJ_ID_OM52 = 0x352,
    OBJ_ID_OM53 = 0x353,
    OBJ_ID_OM54 = 0x354,
    OBJ_ID_OM55 = 0x355,
    OBJ_ID_OM56 = 0x356,
    OBJ_ID_OM57 = 0x357,
    OBJ_ID_OM58 = 0x358,
    OBJ_ID_OM59 = 0x359,
    OBJ_ID_OM5A = 0x35A,
    OBJ_ID_OM5C = 0x35C,
    OBJ_ID_OM5D = 0x35D,
    OBJ_ID_OM5E = 0x35E,
    OBJ_ID_OM5F = 0x35F,
    OBJ_ID_OM60 = 0x360,
    OBJ_ID_OM71 = 0x371,
    OBJ_ID_OM81 = 0x381,
    OBJ_ID_OMB0 = 0x3B0,
    OBJ_ID_OMB1 = 0x3B1,
    OBJ_ID_OMB2 = 0x3B2,
    OBJ_ID_OMB3 = 0x3B3,
    OBJ_ID_OMB5 = 0x3B5,
    OBJ_ID_OMB6 = 0x3B6,
    OBJ_ID_OMBB = 0x3BB,
    OBJ_ID_OMBC = 0x3BC,
    OBJ_ID_OMBD = 0x3BD,
    OBJ_ID_OMBE = 0x3BE,
    OBJ_ID_OMBF = 0x3BF,
    OBJ_ID_OME9 = 0x3E9,
    OBJ_ID_OMEA = 0x3EA,
    OBJ_ID_OMEB = 0x3EB,

    /* cOmItem: what the player can pick up */
    OBJ_ID_ITEM_3C1 = 0x3C1,
    OBJ_ID_ITEM_GOLD_1000 = 0x3C2,
    OBJ_ID_ITEM_GOLD_500 = 0x3C3,
    OBJ_ID_ITEM_GOLD_200 = 0x3C4,
    OBJ_ID_ITEM_LIFE_3C8 = 0x3C8, /* gives life, or 200 gold when the player has all of it */
    OBJ_ID_ITEM_LIFE_3D0 = 0x3D0, /* gives all life, or 1000 gold when the player has it */
    OBJ_ID_ITEM_3D1 = 0x3D1,
    OBJ_ID_ITEM_GOLD_3D2 = 0x3D2,
    OBJ_ID_ITEM_GOLD_3D6 = 0x3D6,
    OBJ_ID_ITEM_GOLD_1000_3D7 = 0x3D7,
    OBJ_ID_ITEM_GOLD_2000 = 0x3D8,
    OBJ_ID_ITEM_KEY = 0x3D9,      /* cCoreSave::getKeyNum */
    OBJ_ID_ITEM_3DA = 0x3DA,      /* 0x3DA to 0x3DD: a thing that is counted, up to 9 */
    OBJ_ID_ITEM_3DB = 0x3DB,
    OBJ_ID_ITEM_3DC = 0x3DC,
    OBJ_ID_ITEM_3DE = 0x3DE,
    OBJ_ID_ITEM_3DF = 0x3DF,
    OBJ_ID_ITEM_3E0 = 0x3E0,
    OBJ_ID_ITEM_3E1 = 0x3E1,
    OBJ_ID_ITEM_3E2 = 0x3E2,
    OBJ_ID_ITEM_KEY_CARD = 0x3E3, /* cCoreSave::getKeyCardNum */
    OBJ_ID_ITEM_NONE = 0x9C1,     /* GUESS: cEmWrap::setDropItem: the enemy leaves nothing */

    OBJ_ID_ITEM_SKILL = 0xA00,    /* and the PL_SKILL: the scroll of a skill */

    /* objects */
    OBJ_ID_OL00 = 0x400,
    OBJ_ID_OL01 = 0x401,
    OBJ_ID_OL02 = 0x402,
    OBJ_ID_OL03 = 0x403,
    OBJ_ID_OL04 = 0x404,
    OBJ_ID_OL05 = 0x405,
    OBJ_ID_OL06 = 0x406,
    OBJ_ID_OL07 = 0x407,
    OBJ_ID_OL08 = 0x408,
    OBJ_ID_OL09 = 0x409,
    OBJ_ID_OL0A = 0x40A,
    OBJ_ID_OL0C = 0x40C,
    OBJ_ID_OL0D = 0x40D,
    OBJ_ID_OL0E = 0x40E,
    OBJ_ID_OL10 = 0x410,
    OBJ_ID_OL11 = 0x411,
    OBJ_ID_OL12 = 0x412,
    OBJ_ID_OL13 = 0x413,
    OBJ_ID_OL14 = 0x414,
    OBJ_ID_OL15 = 0x415,
    OBJ_ID_OL16 = 0x416,
    OBJ_ID_OL17 = 0x417,
    OBJ_ID_OL18 = 0x418,
    OBJ_ID_OL19 = 0x419,
    OBJ_ID_OL1A = 0x41A,
    OBJ_ID_OL1B = 0x41B,
    OBJ_ID_OL1C = 0x41C,
    OBJ_ID_OL1D = 0x41D,
    OBJ_ID_OL1F = 0x41F,
    OBJ_ID_OL20 = 0x420,
    OBJ_ID_OL21 = 0x421,
    OBJ_ID_OL22 = 0x422,
    OBJ_ID_OL23 = 0x423,
    OBJ_ID_OL24 = 0x424,
    OBJ_ID_OL25 = 0x425,
    OBJ_ID_OL26 = 0x426,
    OBJ_ID_OL28 = 0x428,
    OBJ_ID_OL29 = 0x429,
    OBJ_ID_OL2B = 0x42B,
    OBJ_ID_OL2C = 0x42C,
    OBJ_ID_OL2D = 0x42D,
    OBJ_ID_OL2E = 0x42E,
    OBJ_ID_OL2F = 0x42F,
    OBJ_ID_OL30 = 0x430,
    OBJ_ID_OL31 = 0x431,
    OBJ_ID_OL32 = 0x432,
    OBJ_ID_OL40 = 0x440
};

/* GUESS: the name; the game only shows the code. min is in the range, max is not */
inline bool isIdInRange(int id, int min, int max) { return id >= min && id < max; }

int FileNoFromObjId(eObjId id); /* -1 for an object without a file of its own */
char *FileNameFromObjId(char *name, eObjId id); /* "om/om56.dat"; name has room for 12 characters */

extern const cVec ZeroVec;
extern const cVec V1111; /* {1, 1, 1, 1} */
extern const cVec V0101; /* {0, 1, 0}, up */
extern const cMatrix ZeroMat; /* the unit matrix */

#endif
