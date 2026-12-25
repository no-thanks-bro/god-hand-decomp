/* 61%, 118 of 119 instructions. Open: the switch over ImageType gives beql, the game has beq with the constant 4 in $a1; after it the
   saved registers are exchanged (no: $s3, needs $s4). Next: other forms of the test of ClutColors and of the division */
void Tim2Load(u8 no, TIM2_FILEHEADER *pFile, u32 tbp, u32 cbp) {
    TIM2_PICTUREHEADER *ph = pFile->FormatId == 0 ? (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x10) : (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x80);
    int clutNo;
    if (cbp < CLUT_ADDR) {
        cbp -= CLUT_ADDR;
        clutNo = cbp / 32;
        clutNo += (cbp % 32 - 4) / 8;
    } else {
        clutNo = (cbp - CLUT_ADDR) / 4 + 32;
    }
    for (u32 i = 0; i < pFile->Pictures; i++) {
        int start = tbp;
        tbp = Tim2LoadImage(ph, start);
        TexWork[no].clutNo = clutNo;
        clutNo = Tim2LoadClut(ph, clutNo);
        TexWork[no].used = 1;
        TexWork[no].type = TEX_WORK::TYPE_TIM2;
        TexWork[no].clutNum = 0;
        if (ph->ClutColors) {
            switch (ph->ImageType) {
            case TIM2_IDTEX4:
                TexWork[no].clutNum = (ph->ClutColors + 15) / 16;
                break;
            case TIM2_IDTEX8:
                TexWork[no].clutNum = (ph->ClutColors + 255) / 256;
                break;
            }
        }
        TexWork[no].size = tbp - start;
        TexWork[no].pImage = ph;
        TexWork[no].num = 1;
        TexWork[no].w = ph->ImageWidth;
        TexWork[no].h = ph->ImageHeight;
        TexWork[no].tex0 = ph->GsTex0;
        TexWork[no].tex1 = ph->GsTex1;
        no++;
        ph = (TIM2_PICTUREHEADER *)((u8 *)ph + ph->TotalSize);
    }
}
