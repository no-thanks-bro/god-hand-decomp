/* r023, whole file: all 3 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "bit.h"
#include "cGameObj.h"
#include "cScenario.h"
#include "Sys.h"

/* stand-ins: begin */
class cMovie { public: int Start(int no, bool a); void Stop(u32 id); int GetStatus(u32 id); u8 f[0x28]; };
extern cMovie Movie;
class cPlBase : public cGameObj { public: void setHp(s16 hp) { if (hp >= m_Hp) { m_HpMax = m_Hp; } else { m_HpMax = hp; } } };
cPlBase *Getplayer();
class classFADE {
public:
    void start(u32 a, u32 frames, u32 b, u32 color, u32 c, u32 d);
    u8 field_0x00[0x28];
};
extern classFADE Fade;
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
void KeyStop();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void displayScrollLayer(u32 layer, bool on);
/* stand-ins: end */

class cR023 {
public:
    static void ending();
};

static cR023 *pRoom;

void R023Init() {
    pRoom = new cR023;
    bitOn(Sys.m_StopFlag, 31);
    bitOn(Sys.m_StopFlag, 30);
    bitOn(Sys.m_StopFlag, 29);
    bitOn(Sys.m_StopFlag, 28);
    bitOn(Sys.m_StopFlag, 19);
    bitOn(Sys.m_StopFlag, 13);
    bitOn(Sys.m_StopFlag, 18);
    bitOn(Sys.m_StopFlag, 14);
    bitOn(Sys.m_StopFlag2, 23);
    bitOn(Sys.m_StopFlag2, 31);
    bitOn(Sys.m_StopFlag2, 30);
    bitOn(Sys.m_StopFlag2, 29);
    bitOn(Sys.m_StopFlag2, 28);
    bitOn(Sys.m_StopFlag2, 25);
    bitOn(Sys.m_StopFlag2, 24);
    bitOn(Sys.m_StopFlag2, 26);
    bitOn(Sys.m_StopFlag2, 27);
    bitOn(Sys.m_StopFlag2, 25);
    KeyStop();
    Set_bg_mode(1, 0, 0, 0);
    Sce()->taskExec(cR023::ending, -1);
}

void R023Move() {
    Set_bg_mode(1, 0, 0, 0);
    bitOn(Sys.m_StopFlag, 14);
    bitOn(Sys.m_StopFlag2, 31);
}

void cR023::ending() {
    int movie = Movie.Start(1, true);
    while (1) {
        bitOn(Sys.m_StopFlag2, 25);
        if (!Movie.GetStatus(movie)) {
            break;
        }
        Sce()->sleep(1);
    }
    Fade.start(0, 10, 0, 0, 0xFF000000, 0);
    Sce()->sleep(2);
    Movie.Stop(movie);
    if (!bitCk(Sys.m_Flag58c, 0x35)) {
        bitOn(Sys.m_StopFlag2, 31);
        Set_bg_mode(1, 0, 0, 0);
        Fade.start(0, 10, 0, 0, 0xFF000000, 0);
        Sce()->beginRoomJump(0x22, *Getplayer()->getPos(), Getplayer()->getRot()->y, 0, 0, 1);
    }
    Sce()->exit();
}
