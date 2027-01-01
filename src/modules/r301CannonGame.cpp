#include "bit.h"
#include "cCamManager.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cObjBaseArray.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "capVu0.h"
#include "classFADE.h"
#include "espSys.h"
#include "libvu0.h"
#include "mtx.h"
#include "pl00.h"
#include "r301CannonGame.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_KEY_WRONG = 0xB2
};

/* the layers of the scenery */
enum {
    LAYER_MAST = 1,
    LAYER_MAST_BROKEN = 2
};

enum {
    AT_PLAYER = 1 /* where the player stands in the game */
};

/* GUESS: the name; without the height */
inline f32 getLengthXZ(cVec v) { return sqrtf(v.x * v.x + v.z * v.z); }

cR301CannonGame::cR301CannonGame() : m_Flag(0) {
    m_pCamera = 0;
    m_pMast = 0;
    for (int i = 0; i < CANNON_NUM; i++) {
        m_pCannon[i] = 0;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        m_pBall[i] = 0;
    }
}

cR301CannonGame::~cR301CannonGame() {
}

void cR301CannonGame::Initialize() {
    m_pCannon[CANNON_UP] = scrArray.SearchScroll("ca_up");
    m_pCannon[CANNON_DOWN] = scrArray.SearchScroll("ca_down");
    m_pCannon[CANNON_RIGHT] = scrArray.SearchScroll("ca_right");
    m_pCannon[CANNON_LEFT] = scrArray.SearchScroll("ca_left");
    m_pMast = objbaseArray.SearchOM("mast");
    m_Mode = MODE_START_WAIT;
    m_Step = 0;
    m_Flag = 0;
    displayScrollLayer(LAYER_MAST, true);
    displayScrollLayer(LAYER_MAST_BROKEN, false);
    g_CollScr.SetLayerCollEnable(LAYER_MAST, true);
    g_CollScr.SetLayerCollEnable(LAYER_MAST_BROKEN, true);
    cVec move[CANNON_NUM] = {
        cVec(0.0f, 4.8f / 30.0f, 8.0f / 30.0f),
        cVec(0.0f, 5.4f / 30.0f, 8.3f / 30.0f),
        cVec(0.0f, 5.0f / 30.0f, 8.3f / 30.0f),
        cVec(0.0f, 5.0f / 30.0f, 8.3f / 30.0f)};
    m_Move[CANNON_UP] = move[0];
    m_Move[CANNON_DOWN] = move[1];
    m_Move[CANNON_RIGHT] = move[2];
    m_Move[CANNON_LEFT] = move[3];
    m_Gravity = -0.108f / 30.0f;
    bitOff(m_Flag, BIT_ID);
}

void cR301CannonGame::Main() {
    static void (cR301CannonGame::*modes[])() = {
        &cR301CannonGame::ExecStartWait, &cR301CannonGame::ExecStart, &cR301CannonGame::ExecGame, &cR301CannonGame::ExecMastBreakDown, &cR301CannonGame::ExecGameEnd};

    (this->*modes[m_Mode])();
    if (bitTest(m_Flag, BIT_ID)) {
        m_Id.Move();
        m_Id.Trans();
    }
}

void cR301CannonGame::ExecStartWait() {
}

void cR301CannonGame::ExecStart() {
    if (!Getplayer()) {
        return;
    }
    switch (m_Step) {
    case START_INIT:
        m_Id.Initialize();
        m_WaveTimer = 0;
        m_BallTimer = 30;
        m_Wave = 0;
        m_WaveBallNum = 0;
        m_WaveBallCount = 0;
        m_WaveHitNum = 0;
        m_MastHitNum = 0;
        m_MastHitTimer = 0;
        switch (CoreSave.getGameLevel()) {
        default:
        case GAME_LEVEL_1:
            m_BallInterval = 15;
            m_MastHitMax = 15;
            m_WaveMax = 3;
            break;
        case GAME_LEVEL_2:
            m_BallInterval = 15;
            m_MastHitMax = 20;
            m_WaveMax = 3;
            break;
        case GAME_LEVEL_3:
            m_BallInterval = 15;
            m_MastHitMax = 20;
            m_WaveMax = 4;
            break;
        case GAME_LEVEL_4:
            m_BallInterval = 12;
            m_MastHitMax = 20;
            m_WaveMax = 4;
            break;
        case GAME_LEVEL_MAX:
            m_BallInterval = 11;
            m_MastHitMax = 20;
            m_WaveMax = 5;
            break;
        }
        bitOn(m_Flag, BIT_ID);
        ((pl00 *)Getplayer())->CannonGameMode(1);
        m_Step++;
    case START_PLAYER: {
        bitOn(m_Flag, BIT_READY);
        cVec pos;
        g_SceAt.getCenterPos(AT_PLAYER, pos);
        Getplayer()->setPos(pos);
        Getplayer()->m_Rot.y = PI;
        m_Step++;
        break;
    }
    case START_SCENE:
        m_Step++;
        break;
    case START_SCENE_WAIT:
        if (bitTest(m_Flag, BIT_SCENE_END)) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            m_Step++;
        }
        break;
    case START_FADE_OUT_WAIT:
        if (Fade.isEnd()) {
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            SetCannonGameCamera(cVec(-5.43f, 6.18f, 32.2f), cVec(-6.09f, 6.15f, 28.55f));
            m_Step++;
        }
        break;
    case START_FADE_IN:
        m_HelpTimer = 30;
        m_Step++;
        break;
    case START_HELP:
        if (m_HelpTimer == 0) {
            bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
            m_Id.ExplanationDisp(true);
            m_Step++;
        } else {
            m_HelpTimer--;
        }
        break;
    case START_HELP_WAIT:
        if (Sys.m_Key.m_Push & (KEY_ACT_0 | KEY_ACT_1 | KEY_ACT_2 | KEY_ACT_3)) {
            bitOff(Sys.m_StopFlag[0], cSys::STOP_PL);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_EM);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_OM);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
            Snd.SetBgmState(BGM_STATE_2);
            m_Id.ExplanationDisp(false);
            m_Id.SetCountDownAnim(true);
            m_Step++;
        }
        break;
    case START_COUNT_DOWN:
        if (m_Id.isCountDownEnd()) {
            SetMode(MODE_GAME);
        }
        break;
    }
}

void cR301CannonGame::ExecGame() {
    cPlBase *pPl = Getplayer();
    if (!pPl) {
        return;
    }
    bitOff(m_Flag, BIT_PL_DAMAGE);
    switch (m_Step) {
    case GAME_START:
        field_0x450 = 0;
        m_Step = GAME_WAVE;
        break;
    case GAME_WAVE:
        if (m_WaveTimer) {
            m_WaveTimer--;
        } else {
            for (int i = 0; i < BALL_NUM; i++) {
                m_pBall[i] = 0;
            }
            int ballNum[] = {1, 2, 3, 4, 5};
            m_WaveBallNum = ballNum[m_Wave];
            m_WaveBallCount = 0;
            m_WaveHitNum = 0;
            m_Step++;
        }
        break;
    case GAME_SHOOT:
        if (m_WaveBallCount < m_WaveBallNum) {
            if (m_BallTimer) {
                m_BallTimer--;
            } else if (m_WaveBallCount < BALL_NUM) {
                m_pBall[m_WaveBallCount] = CreateCannonBall(irand() % CANNON_NUM);
                m_BallTimer = m_BallInterval;
                m_WaveBallCount++;
                if (m_WaveBallCount >= m_WaveBallNum) {
                    m_Step++;
                }
            }
        }
        break;
    case GAME_WAVE_END: {
        int isBall = 0;
        for (int i = 0; i < BALL_NUM; i++) {
            if (m_Ball[i].IsFlag(cR301CannonBall::BIT_USED)) {
                isBall = 1;
            }
        }
        if (!isBall) {
            if (m_Wave < m_WaveMax - 1 && m_WaveHitNum == m_WaveBallNum) {
                m_Wave++;
            }
            m_Step = GAME_START;
            m_WaveTimer = 75;
        }
        break;
    }
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && !m_pBall[i]->IsFlag(cR301CannonBall::BIT_KICK) && !m_pBall[i]->IsFlag(cR301CannonBall::BIT_MISS)) {
            switch (ChkReflectKeyInput(m_pBall[i])) {
            case KEY_INPUT_FAR:
                m_pBall[i]->SetColor(1.0f, 1.0f, 1.0f);
                break;
            case KEY_INPUT_NONE:
                m_pBall[i]->SetColor(1.0f, 0.0f, 0.0f);
                break;
            case KEY_INPUT_OK:
                bitOn(m_pBall[i]->m_Flag, cR301CannonBall::BIT_KICK);
                m_pBall[i]->SetColor(1.0f, 1.0f, 1.0f);
                break;
            case KEY_INPUT_WRONG:
                Snd.SeCall(SE_BLK_ROOM, SE_KEY_WRONG, pCamWork->m_Pos, 0, 0);
            case KEY_INPUT_NEAR:
                bitOn(m_pBall[i]->m_Flag, cR301CannonBall::BIT_MISS);
                m_pBall[i]->SetColor(1.0f, 1.0f, 1.0f);
                break;
            }
            break;
        }
    }
    if (pPl->m_Hp > 0) {
        ChkCannonBallReflect();
        for (int i = 0; i < BALL_NUM; i++) {
            if (m_pBall[i]) {
                m_pBall[i]->Main();
            }
        }
        ChkMastCannonBallHit();
        if (m_MastHitNum >= m_MastHitMax) {
            bitOff(m_Flag, BIT_ID);
            for (int i = 0; i < BALL_NUM; i++) {
                DeleteCannonBall(i);
            }
            Snd.SetBgmState(BGM_STATE_3);
            SetMode(MODE_MAST_BREAK_DOWN);
        } else {
            ChkPlCannonBallHit();
        }
    }
}

void cR301CannonGame::ExecMastBreakDown() {
    switch (m_Step) {
    case BREAK_START:
        bitOn(m_Flag, BIT_BREAK);
        if (m_pMast->m_Rno0 == 0) {
            m_pMast->m_Rno0 = 1;
        }
        Snd.SeCall(SE_BLK_ROOM, 50, *m_pMast->m_pPos, 0, 0);
        m_BreakTimer = 30;
        m_Step++;
        break;
    case BREAK_SCENE_WAIT:
        if (bitTest(m_Flag, BIT_BREAK_END)) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            m_Step++;
        }
        break;
    case BREAK_FADE_OUT_WAIT:
        if (Fade.isEnd()) {
            m_pMast->m_Rno0 = 2;
            displayScrollLayer(LAYER_MAST, false);
            displayScrollLayer(LAYER_MAST_BROKEN, true);
            g_CollScr.SetLayerCollEnable(LAYER_MAST, false);
            g_CollScr.SetLayerCollEnable(LAYER_MAST_BROKEN, true);
            bitOn(m_Flag, BIT_END);
            ClearCannonGameCamera();
            m_Id.Release();
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            m_Step++;
        }
        break;
    case BREAK_FADE_IN:
        m_Step++;
        break;
    case BREAK_END:
        SetMode(MODE_GAME_END);
        break;
    }
}

void cR301CannonGame::ExecGameEnd() {
    switch (m_Step) {
    case END_START:
        m_Step = END_PLAYER;
        break;
    case END_PLAYER:
        int level; /* GUESS: the game shows only the empty cases of the switch; what they set is gone */
        switch (CoreSave.getGameLevel()) {
        case GAME_LEVEL_1:
            level = 1;
            break;
        case GAME_LEVEL_2:
            level = 2;
            break;
        case GAME_LEVEL_3:
            level = 3;
            break;
        case GAME_LEVEL_4:
            level = 4;
            break;
        case GAME_LEVEL_MAX:
            level = 5;
            break;
        }
        Snd.SetBgmState(BGM_STATE_0);
        ((pl00 *)Getplayer())->CannonGameMode(0);
        m_Step++;
        break;
    case END_WAIT:
        break;
    }
}

void cR301CannonGame::ChkMastCannonBallHit() {
    if (!m_pMast) {
        return;
    }
    if (m_MastHitTimer) {
        m_MastHitTimer--;
        return;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_REFLECT)) {
            cVec mastPos = *m_pMast->m_pPos;
            cVec pos;
            m_pBall[i]->GetPos(pos);
            f32 y = pos.y;
            mastPos.y = 0.0f;
            pos.y = 0.0f;
            if (getLengthXZ(mastPos - pos) <= 5.0f) {
                cVec effPos = mastPos;
                effPos.y = y;
                SetEffectPos(eEffDataType_Room, eEffId_5, 0, effPos, 1.0f, -1);
                Snd.SeCall(SE_BLK_CORE, SE_NO_CRASH, effPos, 0, 0);
                m_MastHitNum++;
                m_MastHitTimer = 10;
                m_WaveHitNum++;
                m_pBall[i]->Delete();
                m_pBall[i] = 0;
                break;
            }
        }
    }
}

cR301CannonBall *cR301CannonGame::CreateCannonBall(u16 cannon) {
    if (!m_pCannon[CANNON_UP] || !m_pCannon[CANNON_DOWN] || !m_pCannon[CANNON_RIGHT] || !m_pCannon[CANNON_LEFT]) {
        return 0;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (!m_Ball[i].IsFlag(cR301CannonBall::BIT_USED)) {
            cVec center;
            g_SceAt.getCenterPos(AT_PLAYER, center);
            cVec diff = center - *m_pCannon[cannon]->m_pPos;
            cVec rot(0.0f, capVu0Atan2(diff.x, diff.z), 0.0f);
            cMatrix mtx;
            cVec move;
            MtxInitRotVec(mtx, rot, 0);
            sceVu0ApplyMatrix(move, mtx, getMove(cannon));
            m_Ball[i].Create(*m_pCannon[cannon]->m_pPos, rot, 1.5f, move, m_Gravity, cannon);
            return &m_Ball[i];
        }
    }
    return 0;
}

void cR301CannonGame::DeleteCannonBall(u16 no) {
    if (no < BALL_NUM) {
        m_Ball[no].Delete();
    }
}

int cR301CannonGame::ChkReflectKeyInput(cR301CannonBall *pBall) {
    if (!pBall) {
        return KEY_INPUT_FAR;
    }
    cPlBase *pPl = Getplayer();
    if (!pPl) {
        return KEY_INPUT_FAR;
    }
    cVec pos;
    pBall->GetPos(pos);
    f32 dist = getLengthXZ(pos - *pPl->m_pPos);
    if (dist > 6.0f) {
        return KEY_INPUT_FAR;
    }
    if (dist < 1.5f) {
        return KEY_INPUT_NEAR;
    }
    switch (pBall->m_Cannon) {
    case CANNON_UP:
        if (Sys.m_Key.m_Push & (KEY_ACT_0 | KEY_ACT_2 | KEY_ACT_3)) {
            return KEY_INPUT_WRONG;
        }
        if (Sys.m_Key.m_Push & KEY_ACT_1) {
            return KEY_INPUT_OK;
        }
        break;
    case CANNON_DOWN:
        if (Sys.m_Key.m_Push & (KEY_ACT_0 | KEY_ACT_1 | KEY_ACT_3)) {
            return KEY_INPUT_WRONG;
        }
        if (Sys.m_Key.m_Push & KEY_ACT_2) {
            return KEY_INPUT_OK;
        }
        break;
    case CANNON_RIGHT:
        if (Sys.m_Key.m_Push & (KEY_ACT_1 | KEY_ACT_2 | KEY_ACT_3)) {
            return KEY_INPUT_WRONG;
        }
        if (Sys.m_Key.m_Push & KEY_ACT_0) {
            return KEY_INPUT_OK;
        }
        break;
    case CANNON_LEFT:
        if (Sys.m_Key.m_Push & (KEY_ACT_0 | KEY_ACT_1 | KEY_ACT_2)) {
            return KEY_INPUT_WRONG;
        }
        if (Sys.m_Key.m_Push & KEY_ACT_3) {
            return KEY_INPUT_OK;
        }
        break;
    }
    return KEY_INPUT_NONE;
}

void cR301CannonGame::ChkPlCannonBallHit() {
    pl00 *pl = (pl00 *)Getplayer();
    if (!pl) {
        return;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_MISS)) {
            cVec pos;
            m_pBall[i]->GetPos(pos);
            if (getLengthXZ(pos - *pl->m_pPos) <= 1.5f) {
                pl->SetCannonDamage();
                m_pBall[i]->Delete();
                m_pBall[i] = 0;
                bitOn(m_Flag, BIT_PL_DAMAGE);
                break;
            }
        }
    }
}

void cR301CannonGame::ChkCannonBallReflect() {
    pl00 *pl = (pl00 *)Getplayer();
    if (!pl) {
        return;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_KICK) && !m_pBall[i]->IsFlag(cR301CannonBall::BIT_LEG)) {
            cVec pos;
            m_pBall[i]->GetPos(pos);
            if (getLengthXZ(pos - *pl->m_pPos) <= 2.0f) {
                u8 kicks[] = {1, 2, 3, 0}; /* for each cannon */
                pl->SetCannonReflect(kicks[m_pBall[i]->m_Cannon]);
                bitOn(m_pBall[i]->m_Flag, cR301CannonBall::BIT_LEG);
                break;
            }
        }
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_LEG) && !m_pBall[i]->IsFlag(cR301CannonBall::BIT_REFLECT)) {
            cVec pos;
            m_pBall[i]->GetPos(pos);
            if (getLengthXZ(pos - *pl->m_pPos) <= 1.5f) {
                m_pBall[i]->SetReflect();
                break;
            }
        }
    }
}

void cR301CannonGame::SetCannonGameCamera(cVec pos, cVec target) {
    CamManager.setSubScrCamera(0);
    m_pCamera = &CamManager.m_SubScrCamera;
    m_pCamera->m_Pos = pos;
    m_pCamera->m_Target = target;
}

void cR301CannonGame::ClearCannonGameCamera() {
    CamManager.setPlCamera(0);
}
