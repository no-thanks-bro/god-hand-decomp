/* without -mvu0-use-vf0-vf15 this text matches, with it 53.7%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cVram::loadTim2(TIM2_FILEHEADER *pFile, int *pTbp, int *pCbp, int type) {
    TIM2_PICTUREHEADER *ph;
    if (pFile->FormatId == 0) {
        ph = (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x10);
    } else {
        ph = (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x80);
    }
    u32 num = pFile->Pictures;
    int tbp = *pTbp;
    int cbp = *pCbp;
    for (u32 i = 0; i < num; i++) {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
        int psm = psmtbl[ph->ImageType - 1];
        ph->GsTex0.PSM = psm;
        int w = ph->ImageWidth;
        int h = ph->ImageHeight;
        u8 *pImage = (u8 *)ph + ph->HeaderSize;
        sceGsTex0 tex0 = ph->GsTex0;
        int tbw = Tim2CalcBufWidth(psm, w);
        tex0.TBP0 = tbp;
        tex0.TBW = tbw;
        tex0.TCC = 1;
        tex0.CPSM = 0;
        tex0.CSM = 0;
        tex0.CSA = 0;
        tex0.CLD = 1;
        tex0.CBP = cbp;
        u8 *pClut = (u8 *)ph + ph->HeaderSize + ph->ImageSize;
        m_Tex0[m_TexNum][Sys.m_FrameNo & 1].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        sendImage(pImage, psm, tbp, tbw, w, h, 0, type);
        m_ImageNum++;
        if (ph->ImageType == TIM2_IDTEX8) {
            sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else if (ph->ClutSize != 0x40) {
            sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else {
            sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 8, 2, 0, type);
        }
        cbp += 4;
        m_ClutNum++;
        tbp += ph->ImageSize / 256;
        ph++;
    }
    *pTbp = tbp;
    *pCbp = cbp;
}
