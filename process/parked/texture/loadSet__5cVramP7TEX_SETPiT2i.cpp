/* without -mvu0-use-vf0-vf15 this text matches, with it 64.8%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cVram::loadSet(TEX_SET *pSet, int *pTbp, int *pCbp, int type) {
    u32 *pOfs = pSet->ofs;
    int num = pSet->num;
    TIM2_FILEHEADER *pFile = (TIM2_FILEHEADER *)(pOfs[0] + (u32)pSet);
    u8 *pImage = (u8 *)pFile + num * 0x40;
    int tbp = *pTbp;
    int cbp = *pCbp;
    sendImage32(pImage, SCE_GS_PSMT4, tbp, 2, 128, (pSet->imageSize >> 13) << 7, 0, type);
    m_ImageNum++;
    u8 *pClut = pImage + pSet->imageSize;
    u8 i = 0;
    u8 rest = num;
    do {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
        pFile = (TIM2_FILEHEADER *)(pOfs[i] + (u32)pSet);
        TIM2_PICTUREHEADER *ph = (TIM2_PICTUREHEADER *)(pFile + 1);
        int psm = psmtbl[ph->ImageType - 1];
        ph->GsTex0.PSM = psm;
        sceGsTex0 tex0 = ph->GsTex0;
        int tbw = Tim2CalcBufWidth(psm, ph->ImageWidth);
        tex0.TBP0 = tbp;
        tex0.TBW = tbw;
        tex0.TCC = 1;
        tex0.CPSM = 0;
        tex0.CSM = 0;
        tex0.CSA = 0;
        tex0.CLD = 1;
        tex0.CBP = cbp;
        u8 *pData = pClut;
        pClut += ph->ClutSize;
        if (ph->ImageType == TIM2_IDTEX8) {
            sendImage(pData, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else {
            sendImage(pData, SCE_GS_PSMCT32, cbp, 1, 8, 8, 0, type);
        }
        m_ClutNum++;
        cbp += 4;
        m_Tex0[m_TexNum][Sys.m_FrameNo & 1].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        tbp += ph->ImageSize / 256;
        i++;
        rest--;
    } while (rest != 0);
    *pTbp = tbp;
    *pCbp = cbp;
}
