/* menu and movePlay match with the stand-ins below; the other functions are in src/cE3.cpp. Missing: the header of cWorldTime (dbClass) and the one of
   printf(int, ...) (esp01). Then put both and g_E3 into src/cE3.cpp and add to config/symbols/cE3.csv
   `main,0x201f20,__static_initialization_and_destruction_0$cE3,static` and `main,0x201f80,_GLOBAL_$I$src_cE3.cpp,static`.
   g_E3 can only be defined together with movePlay: its call of debugPrint makes the compiler write that function between the two. */
#include <new>
#include "cE3.h"
#include "bit.h"
#include "cGameObj.h"
#include "cScenario.h"
#include "Sys.h"

/* stand-ins */
class cWorldTime {
public:
    void getGlobalHMS(u32 *hour, u32 *minute, u32 *second);
    int m_Frame;
    int field_0x04[4];
};
extern cWorldTime WorldTime;
void printf(int x, int y, int w, int h, int a, int b, const char *format, ...);

cE3 g_E3;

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

void cE3::movePlay() {
    if (Sys.m_RoomNo == 0x20) {
        return;
    }
    if (!bitCk(Sys.m_Flag5e4, 14) && bitCk(Sys.m_Flag5e4, 25)) {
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
