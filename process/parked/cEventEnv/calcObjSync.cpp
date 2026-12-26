/* cEventEnv::calcObjSync, Event:0x5f00: 52.4%, 103 instructions, the original has 101.
   Ours keeps one more register over the calls: the length of the main motion gets a new one; the game puts it into $s3, where `this` was
   (its last use is the argument m_CutNo of getLoopMotionLength), and the loop length into $a3.
   Tried: the work of the actor as a pointer or by index, length with ?: or if, the order of the first tests, return 1/0 or the comparison: all the same.
   Next: a local for m_CutNo or none, getMainMotionLength / getLoopMotionLength in another type (s16 as return value), one variable for length and main. */
/* has the motion that the cut waits for ended? */
int cEventEnv::calcObjSync() {
    EVENT_CUT_WORK *pCut = &m_pCut[m_CutNo];
    if (!(pCut->m_Flag & EVENT_CUT_WORK::FLAG_SYNC_OBJ)) {
        return 1;
    }

    u32 length;
    f32 frame;
    int index = EventMotion.getObjIndex(pCut->m_ObjId, pCut->m_ObjNo);
    if (index == cEventSeqPlayerCommon::PARENT) {
        return 1;
    }
    if (index == cEventSeqPlayerCommon::CAMERA) {
        length = EventCamera.getCutLength(m_CutNo);
        frame = EventCamera.m_Frame;
    } else {
        s16 mainLength = EventActor.getMainMotionLength(index, m_CutNo);
        s16 loopLength = EventActor.getLoopMotionLength(index, m_CutNo);
        int type = EventActor.m_pWork[index].m_MotionType;
        if (type == -1) {
            return 1;
        }
        if (loopLength && type != 1) {
            return 0;
        }
        length = loopLength ? loopLength : mainLength;
        frame = EventActor.m_pWork[index].m_MotionFrame;
    }
    return frame >= length - 1.0f;
}
