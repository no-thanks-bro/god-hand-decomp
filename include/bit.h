/* Flags that are kept as the bits of a word and asked for by their number. */
#ifndef BIT_H
#define BIT_H

#include "types.h"

/* GUESS: the names; the game only shows the code */
inline bool bitTest(u32 flag, int no) { return ((s64)flag >> no) & 1; }
inline bool flagTest(const int &flag, int no) { return ((u64)flag >> no) & 1; } /* for a flag word with a sign */
inline bool flagTest(const u32 &flag, int no) { return ((u64)flag >> no) & 1; }
inline bool isFlag(const u32 &flag, u32 bit) { return (flag & bit) != 0; } /* bit: its value, not its number */
inline bool isFlagClear(int flag, int bit) { return (flag & bit) == 0; } /* bit: its value, not its number */
inline void bitOn(u32 &flag, int no) { flag |= 1 << no; }
inline void bitOff(u32 &flag, int no) { flag &= ~(1 << no); }
inline void bitSet(u32 &flag, int no, bool on) {
    if (on) {
        bitOn(flag, no);
    } else {
        bitOff(flag, no);
    }
}
/* the same for flags that fill several words */
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
inline u32 bitGet(const u32 *flag, int no) { return flag[no >> 5] & (1 << (no & 31)); } /* the bit where it stands, not 0 or 1 */
inline bool flagTest(const u32 *flag, int no) { return ((u64)flag[no >> 5] >> (no & 31)) & 1; }

/* The same for a row of words, counted from the highest bit of the first word. */
inline bool bitCkTop(const u32 *flag, u32 no) { return (flag[no >> 5] & (0x80000000 >> (no & 31))) != 0; }
inline void bitOnTop(u32 *flag, u32 no) { flag[no >> 5] |= 0x80000000 >> (no & 31); }
inline void bitOffTop(u32 *flag, u32 no) { flag[no >> 5] &= ~(0x80000000 >> (no & 31)); }

inline void bitOn(u32 *flag, int no) { flag[no >> 5] |= 1 << (no & 31); }
inline void bitOff(u32 *flag, int no) { flag[no >> 5] &= ~(1 << (no & 31)); }

#endif
