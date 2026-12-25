/* 94.57%, same 92 instructions: the address of m_Id ($s0) is set too early and stepped behind pPlayer instead of in front of it.
   Stuck: which constants loop.c moves out of the loop (tools/loops.py). The game moves the eight masks of the stop flags, but not
   the 1 of `1 << i`. With m_Id[i] and the plain `m_StopGame &= ~(1 << i)` the 1 and five masks move (48.9%): the loop is a few instructions too long
   (56, then 50) for the threshold. The two-step `bit` below keeps the 1 inside, the pointer pId makes the loop short enough.
   The game has `addiu $s0, $s2, 4` at the end of the block in front of the loop, like an address that the loop pass makes from m_Id[i].
   tools/permute.py: 95.65% with m_pPlayer read before `m_IsMove = 0`.
   Excluded: helpers for the eight flags (by pointer, reference, object, none), for the end of a film, bitOff / bitOffTop / masks,
   m_pPlayer[i], int *pId = &m_Id[i] in the loop. Next: a form of m_Id[i] with fewer instructions before the loop pass. */
#include "cMovie.h"
#include "Sys.h"

void cMovie::Move() {
    m_IsMove = 0;
    int i = 0;
    cMoviePlayer *pPlayer = m_pPlayer;
    int *pId = m_Id;
    for (; i < PLAYER_NUM; i++, pId++, pPlayer++) {
        if (!pPlayer->isUse()) {
            if (*pId) {
                *pId = 0;
                if (m_StopGame) {
                    u32 bit = 1;
                    bit <<= i;
                    m_StopGame &= ~bit;
                    if (m_StopGame == 0) {
                        bitOffTop(&Sys.m_StopFlag2, 8);
                        bitOffTop(&Sys.m_StopFlag2, 0);
                        bitOffTop(&Sys.m_StopFlag2, 1);
                        bitOffTop(&Sys.m_StopFlag2, 2);
                        bitOffTop(&Sys.m_StopFlag2, 3);
                        bitOffTop(&Sys.m_StopFlag2, 7);
                        bitOffTop(&Sys.m_StopFlag2, 5);
                        bitOffTop(&Sys.m_StopFlag2, 4);
                    }
                }
            }
        } else {
            pPlayer->Move();
            m_IsMove = 1;
        }
    }
}

