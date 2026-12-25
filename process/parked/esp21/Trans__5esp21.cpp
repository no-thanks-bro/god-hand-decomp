/* 81.7%, 367 instructions for 360; frame and order of the calls fit. In both circle loops ours keeps the addresses of place and mtx (sp + 0x20, sp + 0x30) in
   $s registers for the whole loop (tools/loops.py: "moved ... (plus sp 32)"), so $fp is needed too; the game sets them again before each call (addiu $a0, $sp, 0x20).
   No difference: .v / .m, operator f32 *, casts, `place = place + m_StartPos`, unnamed copies. Worse: mtx declared inside the loop (its place in the frame is wrong then).
   In the line part the end differs a little: the copy of the vector stands behind the conversion of m_Num in the game.
   Next idea: something that makes the loop longer for the compiler or the address less often used, for example one inline function for the body of both loops. */
#include "esp21.h"
#include "capVu0.h"
#include "dbEffErr.h"
#include "mtx.h"
#include "rnd.h"

void esp21::Trans() {
    if (m_Type == TYPE_CIRCLE) {
        if (m_Axis == AXIS_Y) {
            cVec pos = getLocalTranslation();
            cVec radius = pos - m_StartPos;
            cVec place;
            cMatrix mtx;
            u32 seed = m_Seed;
            f32 angle = 0.0f;
            if (m_IsRandom == true) {
                angle += fRand1_1(&seed) * PI;
            }
            cVec rot(0.0f, angle, 0.0f);
            f32 step = 2.0f * PI / m_Num;
            for (u32 i = 0; i < m_Num; i++) {
                MtxInitRotVec(mtx, rot, 0);
                mtx.m[3][1] = m_Range * fRand1_1(&seed);
                if (m_IsRandom == true) {
                    rot.y += fRand1_1(&seed) * PI;
                } else {
                    rot.y += step;
                }
                rot.y = Adjust_theta(rot.y);
                sceVu0ApplyMatrix(place.v, mtx.m, radius.v);
                place += m_StartPos;
                cVec next = place;
                setLocalTranslation(next);
                espBase::Trans();
            }
            cVec next = pos;
            setLocalTranslation(next);
        } else if (m_Axis == AXIS_Z) {
            cVec pos = getLocalTranslation();
            cVec radius = pos - m_StartPos;
            cVec place;
            cMatrix mtx;
            u32 seed = m_Seed;
            f32 angle = 0.0f;
            if (m_IsRandom == true) {
                angle += fRand1_1(&seed) * PI;
            }
            cVec rot(0.0f, getWorldRotation().y, angle);
            f32 step = 2.0f * PI / m_Num;
            for (u32 i = 0; i < m_Num; i++) {
                MtxInitRotVec(mtx, rot, 0);
                mtx.m[3][1] = m_Range * fRand1_1(&seed);
                if (m_IsRandom == true) {
                    rot.z += fRand1_1(&seed) * PI;
                } else {
                    rot.z += step;
                }
                rot.z = Adjust_theta(rot.z);
                sceVu0ApplyMatrix(place.v, mtx.m, radius.v);
                place += m_StartPos;
                cVec next = place;
                setLocalTranslation(next);
                espBase::Trans();
            }
            cVec next = pos;
            setLocalTranslation(next);
        }
    } else {
        cVec pos = getLocalTranslation();
        cVec place;
        cVec step;
        place = pos - m_HalfLine;
        step = m_HalfLine * 2.0f / m_Num;
        for (u32 i = 0; i < m_Num; i++) {
            place += step;
            cVec next = place;
            setLocalTranslation(next);
            espBase::Trans();
        }
        cVec next = pos;
        setLocalTranslation(next);
    }
}
