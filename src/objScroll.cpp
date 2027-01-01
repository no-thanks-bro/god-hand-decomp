#include "objScroll.h"
#include "Sys.h"
#include "bit.h"
#include "cArea.h"
#include "cCamera.h"
#include "cPlBase.h"
#include "cScrArray.h"
#include "capVu0.h"
#include "motion_math.h"
#include "mtx.h"
#include "scroll_set.h"
#include "setScrollFlagScrollLayer.h"
#include "texture.h"


/* GUESS: the names; the pieces that were moved in this frame */
extern int g_ScrollMoveNum;
inline int &ScrollMoveNum() { return g_ScrollMoveNum; }

int objScroll::Initialize() {
    m_SetNo = 0;
    m_Rno0 = 0;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
    m_IsInit = 1;
    m_ObjFlag |= 0x800;
    field_0x32e = 0xFF;
    field_0x330 = 0xFFFF;
    setMeshRefTag(PRG_CLIP_CENTI);
    Sys.m_FrameNo++;
    setMeshRefTag(PRG_CLIP_CENTI);
    Sys.m_FrameNo--;
    setMeshKind();
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_EXTRA_MESH)) {
        setScrollMesh(this, 0);
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_NO_CLIP)) {
        m_ModelFlag |= MODEL_CLIP_OFF;
        getMeshPtr(0)->m_Flag |= MESH::NO_TRANS;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_SORT)) {
        getMeshPtr(0)->m_Flag |= 0x4000;
        m_TexType = cVram::TYPE_ALPHA;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_EFFECT)) {
        setOt(3, 4);
        m_TexType = cVram::TYPE_ALPHA;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_OT_3)) {
        setOt(3, 3);
        m_TexType = cVram::TYPE_ALPHA;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_800000)) {
        getMeshPtr(0)->m_Flag |= MESH::NO_LIGHT;
    }
    m_ScrollU = F16toF32(m_pInfo->m_ScrollU);
    m_ScrollV = F16toF32(m_pInfo->m_ScrollV);
    m_TransFlag |= TRANS_FADE_FAR;
    m_FadeFar = (s16)(m_pInfo->m_FadeFar * 10.0f);
    m_FadeWidth = m_FadeFar * 15 / 100;
    m_TransFlag |= TRANS_FADE_NEAR;
    m_FadeNear = F16toF32(m_pInfo->m_FadeNear);
    setRotSpeed(cVec(RAD(m_pInfo->m_RotSpeed[0]), RAD(m_pInfo->m_RotSpeed[1]), RAD(m_pInfo->m_RotSpeed[2])));
    m_BaseColor = (const f32 *)V1111;
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_NO_DISP)) {
        getMeshPtr(0)->m_Flag |= MESH::NO_DISP;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_BILLBOARD) || bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_BILLBOARD_Y) || bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_GLOW)) {
        bitOnTop(m_ScrollFlag, FLAG_GLOW);
    }
    return 1;
}

void objScroll::Move() {
    f32 rate = scrArray.m_SpeedRate;
    f32 speed = Sys.m_SpeedRate * rate;
    if (!m_IsInit) {
        Initialize();
        calcParts();
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_ALPHA)) {
        Set_test(((u64)max((int)(m_Color.w * 128.0f) - 1, 0) << 4) | 0x5100D);
    } else if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_NO_Z)) {
        Set_test(0x5000D);
    } else if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_ALPHA_NO_Z)) {
        Set_test(((u64)max((int)(m_Color.w * 128.0f) - 1, 0) << 4) | 0x5000D);
    } else if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_TEST_OFF)) {
        Set_test(0x51001);
    } else {
        Set_test(((u64)max((int)(m_Color.w * 128.0f) - 1, 0) << 4) | 0x5100D);
    }
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_SCROLL)) {
        m_Alpha = 0xFF;
        setMeshRefTag(PRG_CENTI);
        u16 dist = Sys.m_ScrNearDist;
        cPlBase *player = Getplayer();
        if (!bitCkTop(m_ScrollFlag, FLAG_FAR)) {
            if (isNearBox(m_Box, m_Mtx, CamWork()->m_Pos, dist, dist, dist) || isNearBox(m_Box, m_Mtx, *player->m_pPos, dist, dist, dist)) {
                setMeshRefTag(PRG_CLIP_CENTI);
            }
        }
        if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_SCR_NEAR) || bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_NEAR)) {
            setMeshRefTag(PRG_CLIP_CENTI);
        }
        return;
    }
    if (bitCkTop(m_ScrollFlag, FLAG_STOP)) {
        return;
    }
    if (scrArray.m_DarkTimeMax > 0) {
        f32 rate = (f32)scrArray.m_DarkTime / scrArray.m_DarkTimeMax;
        m_Color = m_BaseColor * (1.0f - m_pInfo->m_DarkRate / 255.0f * rate);
        if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_HIDE_LIGHT)) {
            m_Color.setW(m_BaseColor.w * ((f32)scrArray.m_DarkTime / scrArray.m_DarkTimeMax));
        } else {
            m_Color.setW(m_BaseColor.w);
        }
    } else if (scrArray.m_IsDark) {
        m_Color = m_BaseColor * (1.0f - m_pInfo->m_DarkRate / 255.0f);
        m_Color.setW(m_BaseColor.w);
    } else {
        m_Color = m_BaseColor;
    }
    scrollTexture();
    ScrollMoveNum()++;
    m_Alpha = 0xFF;
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_ENV_MAP)) {
        f32 rotX;
        f32 rotY;
        MESH *mesh = getMeshPtr(0);
        Turn_dest_Y(CamWork()->m_Pos, CamWork()->m_Rot.x, CamWork()->m_Rot.y, *m_pPos, PI, PI, &rotX, &rotY);
        mesh->m_ScrollV = -rotY / PI;
        mesh->m_ScrollU = rotX / PI;
        mesh->m_ScrollV += ((u32)Sys.m_FrameNo & 0xFF) / 256.0f;
    }
    if (bitCkTop(m_ScrollFlag, FLAG_ROT)) {
        m_Rot += m_RotSpeed * speed;
        Adjust_theta_vec(m_Rot);
        setRotationOrder(4);
        if (!(m_ModelFlag & MODEL_200000)) {
            calcParts();
        }
    }
    if (!bitCkTop(m_ScrollFlag, FLAG_1) && m_pInfo->m_PulseSpeed != 0 && m_pInfo->m_PulseWidth != 0) {
        f32 time = (u32)Sys.m_FrameNo;
        if (!bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_PULSE_FAST)) {
            time /= 16.0f;
        }
        f32 step = m_pInfo->m_PulseSpeed / 256.0f * 2.0f * PI - PI;
        f32 width = m_pInfo->m_PulseWidth / 255.0f * 0.5f;
        f32 light = clampTo(0.0f, capVu0Cos(Adjust_theta(step * time)) * width + width, 1.0f);
        if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_BLINK)) {
            if (light >= 0.5f) {
                light = 1.0f;
            } else {
                light = 0.0f;
            }
        }
        m_BaseColor.x = m_BaseColor.y = m_BaseColor.z = light;
    }
    if (m_pInfo->getBlend() & 0xF) {
        getMeshPtr(0)->setBlend(m_pInfo->getBlend() & 0xF);
    }
    m_PrgNo = PRG_CENTI;
    u16 dist = Sys.m_ScrNearDist;
    cPlBase *player = Getplayer();
    if (!bitCkTop(m_ScrollFlag, FLAG_FAR)) {
        if (isNearBox(m_Box, m_Mtx, CamWork()->m_Pos, dist, dist, dist) || isNearBox(m_Box, m_Mtx, *player->m_pPos, dist, dist, dist)) {
            m_PrgNo = PRG_CLIP_CENTI;
        }
    }
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_SCR_NEAR) || bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_NEAR)) {
        m_PrgNo = PRG_CLIP_CENTI;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_ROT_TEX)) {
        cMatrix mtx;
        cMatrix rot;
        cMatrix trans;
        MESH *mesh = getMeshPtr(0);
        mesh->m_Flag |= MESH::NO_TEX_SCROLL;
        MtxInitTrans2D(mtx, -0.5f, 0.5f);
        MtxInitRot2D(rot, mesh->m_ScrollU);
        mesh->m_ScrollU = Adjust_theta(mesh->m_ScrollU);
        MtxInitTrans2D(trans, 0.5f, -0.5f);
        MtxMultiply(trans, trans, rot);
        MtxMultiply(mtx, trans, mtx);
        mesh->setTexMtx(mtx);
        m_PrgNo = PRG_CLIP_CENTI_TEX_MTX;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_EFFECT) && Sys.m_pEnv) {
        MESH *mesh = getMeshPtr(0);
        mesh->m_ScrollU = (int)(speed * (u32)Sys.m_FrameNo) & 0xFF;
        m_PrgNo = PRG_CLIP_CENTI_ENV_MAP;
        m_OtOffset = -10;
    }
    moveExtra1();
    moveExtra2();
}

void objScroll::turnToCamera() {
    m_ModelFlag &= ~MODEL_200000;
    if (isClip()) {
        m_ModelFlag |= MODEL_200000;
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_BILLBOARD)) {
        m_Rot = CamWork()->m_Rot;
        setRotationOrder(4);
        if (!(m_ModelFlag & MODEL_200000)) {
            calcParts();
        }
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_BILLBOARD_Y)) {
        m_Rot.y = CamWork()->m_Rot.y;
        setRotationOrder(4);
        if (!(m_ModelFlag & MODEL_200000)) {
            calcParts();
        }
    }
    if (bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_GLOW)) {
        cVec dir;
        cVec camDir;
        VecRotVec(dir, cVec(*(const cVec *)V0011), m_Rot, 0);
        VecRotVec(camDir, cVec(*(const cVec *)V0011), CamWork()->m_Rot, 0);
        cVec vec(m_pInfo->m_Pos[0], m_pInfo->m_Pos[1], m_pInfo->m_Pos[2]);
        *m_pPos = vec + dir * 0.01f * max(0.0f, dir.dot(camDir)) * (*m_pPos - CamWork()->m_Pos).magnitudeXZ();
    }
}

bool objScroll::isClip() const {
    if (stopCk(cSys::NOSTOP2_SCROLL)) {
        return true;
    }
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_SCR_CLIP)) {
        return false;
    }
    if (scrArray.m_IsDark) {
        if (scrArray.m_DarkTimeMax <= 0 && bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_HIDE_DARK)) {
            return true;
        }
    } else {
        if (scrArray.m_DarkTimeMax <= 0 && bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_HIDE_LIGHT)) {
            return true;
        }
    }
    if (m_SetNo) {
        if (scrArray.m_DispSet == 0) {
            return true;
        }
    } else {
        if (scrArray.m_DispSet == 1) {
            return true;
        }
    }
    if (m_ModelFlag & MODEL_NO_CLIP_OUT) {
        return true;
    }
    if (m_ModelFlag & MODEL_CLIP_OFF) {
        return false;
    }
    if (!m_Box.isInView(m_Mtx)) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_SCROLL);
}

void objScroll::moveExtra1() {}

void objScroll::moveExtra2() {}

/* GUESS: the name */
inline bool isNotZero(const f32 &a, const f32 &b) { return a != 0.0f || b != 0.0f; }

/* GUESS: the name; begins again after one whole texture */
inline void stepScroll(f32 &pos, f32 step, f32 speed) {
    pos += step * speed;
    if (step < 0.0f) {
        if (pos < -1.0f) {
            pos += 1.0f;
        }
    } else {
        if (pos > 1.0f) {
            pos -= 1.0f;
        }
    }
}

/* GUESS: the name; to and fro, time in degrees */
inline f32 swingScroll(u32 time, f32 step) { return capVu0Cos(Adjust_theta(RAD((f32)time) * step)) * 0.5f; }

void objScroll::scrollTexture() {
    if (isNotZero(m_ScrollU, m_ScrollV)) {
        f32 speed = Sys.m_SpeedRate * scrArray.m_SpeedRate;
        if (!bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_ROT_TEX)) {
            int num = getMeshNum();
            for (int i = 0; i < num; i++) {
                MESH *mesh = getMeshPtr(i);
                if (!bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_SWING_U)) {
                    stepScroll(mesh->m_ScrollU, m_ScrollU, speed);
                } else {
                    mesh->m_ScrollU = swingScroll((u32)Sys.m_FrameNo % 3600, m_ScrollU * speed);
                }
                if (!bitCkTop(&m_pInfo->m_Flag, MESH_INFO::SCR_SWING_V)) {
                    stepScroll(mesh->m_ScrollV, m_ScrollV, speed);
                } else {
                    mesh->m_ScrollV = swingScroll((u32)(Sys.m_FrameNo + 180) % 3600, m_ScrollV * speed);
                }
            }
        } else {
            int num = getMeshNum();
            for (int i = 0; i < num; i++) {
                MESH *mesh = getMeshPtr(i);
                mesh->m_ScrollU += m_ScrollU * speed;
                mesh->m_ScrollV += m_ScrollV * speed;
            }
        }
    }
}

void objScroll::setMeshRefTag(int no) {
    int num = getMeshNum();
    for (int i = 0; i < num; i++) {
        getMeshPtr(i)->setRefTag(no | PRG_ONLY_START);
    }
    setModelRefTag(this, no, Sys.m_FrameNo & 1);
}

void objScroll::Set_test(u64 test) {
    int num = getMeshNum();
    for (int i = 0; i < num; i++) {
        MESH *mesh = getMeshPtr(i);
        setMeshTestReg(mesh, test, 0);
        setMeshTestReg(mesh, test, 1);
    }
}

void objScroll::setMeshKind() {
    int num = getMeshNum();
    switch (m_pInfo->getKind() & 0xF) {
    case MESH_INFO::KIND_FOG_4:
        for (int i = 0; i < num; i++) {
            getMeshPtr(i)->m_Flag |= MESH::FOG_4;
        }
        break;
    case MESH_INFO::KIND_FOG_2:
        for (int i = 0; i < num; i++) {
            getMeshPtr(i)->m_Flag |= MESH::FOG_2;
        }
        break;
    case MESH_INFO::KIND_FOG_3:
        for (int i = 0; i < num; i++) {
            getMeshPtr(i)->m_Flag |= MESH::FOG_3;
        }
        break;
    case MESH_INFO::KIND_FOG_5:
        for (int i = 0; i < num; i++) {
            getMeshPtr(i)->m_Flag |= MESH::FOG_5;
        }
        break;
    case MESH_INFO::KIND_FOG_OFF:
        for (int i = 0; i < num; i++) {
            getMeshPtr(i)->m_Flag |= MESH::FOG_OFF;
        }
        break;
    default:
        for (int i = 0; i < num; i++) {
            getMeshPtr(i)->m_Flag &= ~(MESH::FOG_2 | MESH::FOG_3 | MESH::FOG_4 | MESH::FOG_5 | MESH::FOG_OFF);
        }
        break;
    }
}

inline void objScroll::onFlag(u32 no) { bitOnTop(m_ScrollFlag, no); }

inline void objScroll::offFlag(u32 no) { bitOffTop(m_ScrollFlag, no); }
