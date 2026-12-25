/* 94%, 283 of 283 instructions. Open, all in the first loop: size is set in $v0 and copied to $s5 in front of the loop (ours: in $s5 at once),
   the address of Sys.m_Flag584 is moved out of the loop and the -1 of the division is not (ours: the reverse).
   Excluded: size as u32 or long, a copy of it at the top of the loop, bitTest, flagTest. Next: size from an inline function */
int Tim2LoadClut(TIM2_PICTUREHEADER *ph, int no) {
    if (ph->ClutType == TIM2_NONE) {
        return no;
    }
    int psm;
    if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB16) {
        psm = SCE_GS_PSMCT16;
    } else if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB24) {
        psm = SCE_GS_PSMCT24;
    } else {
        psm = SCE_GS_PSMCT32;
    }
    ph->GsTex0.CPSM = psm;
    ph->GsTex0.CSM = 0;
    ph->GsTex0.CSA = 0;
    ph->GsTex0.CLD = 1;
    ph->GsTex0.CBP = GetClutAddr(no);
    u8 *pClut = (u8 *)ph + ph->HeaderSize + ph->ImageSize;
    sceGsLoadImage image;
    int i;
    switch (ph->ClutType << 8 | ph->ImageType) {
    case (TIM2_RGB16 | TIM2_CLUT_COMPOUND) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB24 | TIM2_CLUT_COMPOUND) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB32 | TIM2_CLUT_COMPOUND) << 8 | TIM2_IDTEX4:
    case TIM2_RGB16 << 8 | TIM2_IDTEX8:
    case TIM2_RGB24 << 8 | TIM2_IDTEX8:
    case TIM2_RGB32 << 8 | TIM2_IDTEX8: {
        int size;
        switch (psm) {
        case SCE_GS_PSMCT32:
            size = 256 * 4;
            break;
        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            size = 256 * 2;
            break;
        default:
            return no;
        }
        for (i = 0; i < ph->ClutColors; i += 256) {
            int h = ph->ClutColors - i < 256 ? (ph->ClutColors - i) / 16 : 16;
            sceGsSetDefLoadImage(&image, GetClutAddr(no), 1, psm, 0, 0, 16, h);
            if (!(Sys.m_Flag584 & 0x20000000)) {
                FlushCache(0);
            } else {
                iFlushCache(0);
            }
            sceGsExecLoadImage(&image, (u128 *)pClut);
            sceGsSyncPath(0, 0);
            no++;
            pClut += size;
        }
        return no;
    }
    case TIM2_RGB16 << 8 | TIM2_IDTEX4:
    case TIM2_RGB24 << 8 | TIM2_IDTEX4:
    case TIM2_RGB32 << 8 | TIM2_IDTEX4:
    case (TIM2_RGB16 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB24 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB32 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB16 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX8:
    case (TIM2_RGB24 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX8:
    case (TIM2_RGB32 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX8:
        for (i = 0; i < ph->ClutColors / 16; i++) {
            int row = i & 15;
            sceGsSetDefLoadImage(&image, GetClutAddr(no + i / 16), 1, psm, (i & 1) * 8, row >> 1 << 1, 8, 2);
            FlushCache(0);
            sceGsExecLoadImage(&image, (u128 *)pClut);
            sceGsSyncPath(0, 0);
            if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB16) {
                pClut += 16 * 2;
            } else if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB24) {
                pClut += 16 * 3;
            } else {
                pClut += 16 * 4;
            }
        }
        no += (ph->ClutColors + 255) / 256;
        break;
    }
    return no;
}
