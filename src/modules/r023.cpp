#include <new>

#include "bg_mode.h"
#include "bit.h"
#include "classFADE.h"
#include "cMovie.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "pad.h"
#include "Sys.h"

class cR023 {
public:
    static void ending();
};

static cR023 *pRoom;

void R023Init() {
    pRoom = new cR023;
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_MESSAGE);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_TIME);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_LIGHT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_MODEL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP_PAD2);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    KeyStop();
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    Sce()->taskExec(cR023::ending, -1);
}

void R023Move() {
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_LIGHT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
}

void cR023::ending() {
    int movie = Movie.Start(1, true);
    while (1) {
        bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        if (!Movie.GetStatus(movie)) {
            break;
        }
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 0);
    Sce()->sleep(2);
    Movie.Stop(movie);
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE)) {
        bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 0);
        Sce()->beginRoomJump(ROOM_CLEAR, *Getplayer()->getPos(), Getplayer()->getRot()->y, 0, 0, 1);
    }
    Sce()->exit();
}
