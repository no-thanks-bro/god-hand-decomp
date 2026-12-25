/* The whole file matches (9 of 9 functions) with the stand-ins below. src/cE3.cpp has only the functions that need none.
   Next step: replace the stand-ins by classFADE.h and bg_mode.h (both are there now), dbClass (cWorldTime), classPAD_WORK.h (KeyStop), the headers of
   Getplayer() and of printf(int, ...) (esp01), then copy the file over src/cE3.cpp and add to
   config/symbols/cE3.csv `main,0x201f20,__static_initialization_and_destruction_0$cE3,static` and `main,0x201f80,_GLOBAL_$I$src_cE3.cpp,static`.
   g_E3 can only be defined together with movePlay: its call of debugPrint makes the compiler write that function between the two. Fade.isEnd(): `srl 2; andi 1` on the u8 needs an inline with a u32. */
#include <new>
#include "cE3.h"
#include "bit.h"
#include "cGameObj.h"
#include "cScenario.h"
#include "Sys.h"

/* stand-ins */
inline int flagTest8(u32 flag, int no) { return (flag >> no) & 1; }
class classFADE {
public:
    void start(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
    void kill();
    u8 field_0x00[0x1C];
    u8 m_Status;
    u8 field_0x1d[0xB];
    u8 status() { return m_Status; }
    bool isEnd() { return flagTest8(m_Status, 2); }
};
extern classFADE Fade;
class cWorldTime {
public:
    void getGlobalHMS(u32 *hour, u32 *minute, u32 *second);
    int m_Frame;
    int field_0x04[4];
};
extern cWorldTime WorldTime;
void KeyStop();
cGameObj *Getplayer();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void printf(int x, int y, int w, int h, int a, int b, const char *format, ...);

cE3 g_E3;

void cE3::init() {
    m_Mode = MODE_PLAY;
    m_Step = 0;
}

void cE3::menu() {
    if (!bitCk(Sys.m_Flag58c, 75)) {
        return;
    }
    if (!Sys.m_Pad[1].m_Connected) {
        return;
    }
    if (m_TimeLimit > 0) {
        printf(10, 16, 50, 50, 0, 0, "TIME LIMIT = %d [min]", m_TimeLimit);
    } else {
        printf(10, 16, 50, 50, 0, 0, "TIME LIMIT = unlimited");
    }
    if (Sys.m_Pad[1].m_Onon & PAD_RIGHT) {
        m_TimeLimit++;
    }
    if (Sys.m_Pad[1].m_Onon & PAD_LEFT) {
        m_TimeLimit--;
    }
    m_TimeLimit = m_TimeLimit < 0 ? 0 : m_TimeLimit > 120 ? 120 : m_TimeLimit;
}

void cE3::move() {
    switch (m_Mode) {
    case MODE_PLAY:
        movePlay();
        break;
    case MODE_ENDING:
        moveEnding();
        break;
    }
}

void cE3::movePlay() {
    if (Sys.m_RoomNo == 0x20) {
        return;
    }
    if (!bitCk(Sys.m_Unknown5E4, 14) && bitCk(Sys.m_Unknown5E4, 25)) {
        return;
    }
    if (bitCk(Sys.m_Flag58c, 31)) {
        return;
    }
    if (m_TimeLimit > 0) {
        u32 minute;
        WorldTime.getGlobalHMS(0, &minute, 0);
        if (minute >= m_TimeLimit) {
            setEnding(true);
        }
        g_Sce->debugPrint("limit=%d", m_TimeLimit * 1800 - WorldTime.m_Frame);
    }
    if (flagTest((const int &)Sys.m_Flag584, 3)) {
        setEnding(true);
    }
}

void cE3::moveEnding() {
    switch (m_Step) {
    case 0:
        if (m_Fade) {
            Fade.start(0, 10, 0, 0, 0xFF000000, 60);
        } else {
            Fade.start(0, 10, 0, 0xFF000000, 0xFF000000, 60);
        }
        m_Step++;
    case 1:
        if (Fade.isEnd()) {
            bitOn(Sys.m_StopFlag, 31);
            bitOn(Sys.m_StopFlag, 30);
            bitOn(Sys.m_StopFlag, 29);
            bitOn(Sys.m_StopFlag, 28);
            bitOn(Sys.m_StopFlag, 27);
            bitOn(Sys.m_StopFlag, 26);
            bitOn(Sys.m_StopFlag, 23);
            bitOn(Sys.m_StopFlag, 14);
            Set_bg_mode(1, 0, 0, 0);
            Fade.kill();
            m_Step++;
        }
        break;
    case 2:
        bitOff(Sys.m_Flag584, 3);
        bitOn(Sys.m_Flag584, 15);
        break;
    }
}

void cE3::setEnding(bool fade) {
    bitOn(Sys.m_Unknown5E4[0], 30);
    bitOn(Sys.m_Unknown5E4[0], 6);
    bitOn(Sys.m_StopFlag, 13);
    KeyStop();
    bitOn(Sys.m_StopFlag, 22);
    bitOn(Sys.m_StopFlag, 20);
    bitOn(Sys.m_Flag584, 3);
    Getplayer()->field_0x54c = 100.0f;
    m_Fade = fade;
    m_Mode = MODE_ENDING;
}
