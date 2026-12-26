/* gameLoop__5cGame: 95%; the value of (m_NoSubScrTime == 0) is kept and compared with the result of CkSubScreen, not a constant 1 */
/* GUESS: the names of the types and variables; the files that are always there for the player */
struct PL_FILE {
    int m_Id; /* 0x0 eObjId, 0xFFFF: the end */
    int m_No; /* 0x4 of the place in PlFile */
};
extern PL_FILE *PlFileTbl;
extern void *PlFile[];

extern int FrameTime; /* GUESS: the name; how long the last frame took */
extern int D_005CAFF4;
extern u8 D_005FEC58[];

void cGame::gameLoop() {
    FrameTime = *T1_COUNT;
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_E3.move();
    }
    checkPath();
    if ((Sys.m_Key.m_Push & 0x200000) && m_NoSubScrTime == 0 && !bitCk(Sys.m_Flag5e4, 21) && !bitCk(Sys.m_Flag5e4, 14) &&
        !bitCk(Sys.m_Flag5e4, 25) && !bitCk(Sys.m_StopFlag, 25) && ((pl00 *)Getplayer())->CkSubScreen() == 1) {
        SubScr->SubScrOn((eSubScrId)0, 0, 0);
    }
    if (m_NoSubScrTime != 0) {
        m_NoSubScrTime--;
    }
    Move();
    D_005CAFF4 = 0;
    Trans();
    FrameTime -= *T1_COUNT;
}
