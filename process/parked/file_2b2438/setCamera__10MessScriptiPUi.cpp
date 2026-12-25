/* 93.33%, 60 of 60 instructions. Stuck: registers at 6 places: the address of the camera that is written is given out first in the game.
   Tried: memcpy with pCamWork and CamWork(). Next: a local pointer for the target, a copy of a struct. */
int MessScript::setCamera(int kind, u32 *data) {
    if (m_CamKind == kind && m_pCamData == data) {
        return 0;
    }
    if (Sys.m_Flag5e4[0] & 0x20000000) {
        return 0;
    }
    if (kind == 0) {
        startCamera();
        memcpy(CamWork(), &SaveCam, sizeof(cCamera));
    } else if (m_CamKind == 0) {
        memcpy(&SaveCam, CamWork(), sizeof(cCamera));
    }
    m_CamKind = kind;
    m_pCamData = data;
    return 1;
}
