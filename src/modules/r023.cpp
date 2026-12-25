#include <new>

#include "bg_mode.h"
#include "bit.h"
#include "cGameObj.h"
#include "classFADE.h"
#include "cMovie.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "pad.h"
#include "Sys.h"
#include "types.h"

class cR023 {
public:
    static void ending();
};

static cR023 *pRoom;

void R023Init() {
    pRoom = new cR023;
    bitOn(Sys.m_StopFlag[0], 31);
    bitOn(Sys.m_StopFlag[0], 30);
    bitOn(Sys.m_StopFlag[0], 29);
    bitOn(Sys.m_StopFlag[0], 28);
    bitOn(Sys.m_StopFlag[0], 19);
    bitOn(Sys.m_StopFlag[0], 13);
    bitOn(Sys.m_StopFlag[0], 18);
    bitOn(Sys.m_StopFlag[0], 14);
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
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    Sce()->taskExec(cR023::ending, -1);
}

void R023Move() {
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    bitOn(Sys.m_StopFlag[0], 14);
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
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        Fade.start(0, 10, 0, 0, 0xFF000000, 0);
        Sce()->beginRoomJump(0x22, *Getplayer()->getPos(), Getplayer()->getRot()->y, 0, 0, 1);
    }
    Sce()->exit();
}
