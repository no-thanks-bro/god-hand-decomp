#include "cEventMotion.h"
#include "cEventActor.h"
#include "cEventCamera.h"
#include "cObjBase.h"

int cEventMotion::getObjIndex(u16 id, u8 no) const {
    if (id == 0xFFFF) {
        return -1;
    }
    return EventActor.getObjIndex(id, no);
}

cObjBase *cEventMotion::getObjPtr(u16 id, u8 no) const {
    if (id == 0xFFFF) {
        return 0;
    }
    return EventActor.getObjPtr(id, no);
}

int cEventMotion::isMotionFrame(s8 actor, u8 cut, u8 type, s16 frame) const {
    if (actor < 0) {
        return EventCamera.isMotionFrame(cut, frame);
    }
    return EventActor.isMotionFrame(actor, cut, type, frame);
}

int cEventMotion::getMotionNo(s8 actor) const {
    return actor < 0 ? EventCamera.m_CutNo : EventActor.m_pWork[actor].m_MotionNo;
}

int cEventMotion::getMotionType(s8 actor) const {
    return actor < 0 ? EventCamera.m_CutType : EventActor.m_pWork[actor].m_MotionType;
}

f32 cEventMotion::getMotionFrame(s8 actor) const {
    if (actor < 0) {
        return EventCamera.m_Frame;
    }
    return EventActor.m_pWork[actor].m_MotionFrame;
}

int cEventMotion::getMotionLoopTimes(s8 actor) const {
    if (actor < 0) {
        return EventCamera.m_LoopTimes;
    }
    return EventActor.m_pWork[actor].m_LoopTimes;
}

int cEventMotion::isHaveMainMotion(s8 actor, u8 cut) {
    if (actor < 0) {
        return 1;
    }
    return EventActor.isHaveMainMotion(actor, cut);
}

s16 cEventMotion::debugGetMotionLength(s8 actor, u8 cut, u8 type) const {
    if (actor < 0) {
        return EventCamera.getCutLength(cut);
    }
    return EventActor.debugGetMotionLength(actor, cut, type);
}

int cEventMotion::debugGetObjId(s8 actor) const {
    if (actor >= 0) {
        return EventActor.m_pWork[actor].m_pObj->m_Id;
    }
    return 0xFFFF;
}

int cEventMotion::debugGetObjNo(s8 actor) const {
    return actor >= 0 ? EventActor.m_pWork[actor].m_ObjNo : 0;
}

cEventMotion EventMotion;
