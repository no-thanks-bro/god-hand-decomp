/* About 95% (235 of 247 at their place). The same 247 instructions in the same order of kinds; open is only the order of equal ones (which of two displays, of four drawing parts is loaded and stored first) and with it the registers.
   Proven: sceGsDispfb has fields of 32 bits (as sceGsDisplay), MAGV is not set, FBW is DISPLAY_OUT_W / 64, both displays get DW, DH, FBW from one chained assignment (a = b = value: that gives the copies),
   PSM is set one after the other, DY is the last group. Sys is made anew by itself once the registers are full.
   The game loads: dispfb of 0, frame 01, 02, dispfb of 1, frame 11, 12, DISPLAY_PSM, zbuf 01, 02, 12, smode2 of 0, 1, zbuf 11; and it stores frame 11, smode2 0, 1, colour 1, frame 01, zbuf 01, frame 02, zbuf 02, zbuf 11, frame 12, zbuf 12, colour 0, dispfb 0, then dispfb 1, display 0, 1.
   This text came out of such a search (an order nobody writes; when one matches, look for a plain one with the same result). Next: the order of the statements by a search with random moves (all versions in one file under other names: 60 a second), measured with registers and offsets; frame and zbuf with fields of 32 bits. */
void setDispEnv() {
    sceGsDBuffDc *db = &Sys.m_DBuff;
    sceGsSetDefDBuffDc(db, SCE_GS_PSMCT32, DISPLAY_W, DISPLAY_H, 2, SCE_GS_PSMZ16S, 1);
    db->disp[0].dispfb.FBP = 0;
    db->disp[1].dispfb.FBP = 0;
    db->disp[1].smode2.FFMD = db->disp[0].smode2.FFMD = 0;
    *(u64 *)&db->clear1.rgbaq = *(u64 *)&db->clear0.rgbaq = SCE_GS_SET_RGBAQ(Sys.m_BgColor & 0xFF, (Sys.m_BgColor & 0xFF00) >> 8, (Sys.m_BgColor >> 16) & 0xFF, 0, 0x3F800000);
    db->disp[0].dispfb.PSM = DISPLAY_PSM;
    db->disp[1].dispfb.PSM = DISPLAY_PSM;
    db->draw02.frame.FBP = 0x70;
    db->draw01.frame.FBP = 0x70;
    db->draw12.frame.FBP = 0x70;
    db->draw01.zbuf.ZBP = 0xF8;
    db->draw02.frame.PSM = db->draw01.frame.PSM = SCE_GS_PSMCT32;
    db->draw02.zbuf.ZBP = 0xF8;
    db->draw11.frame.FBP = 0x70;
    db->draw12.frame.PSM = SCE_GS_PSMCT32;
    db->disp[0].display.DX += Sys.m_DispX;
    db->draw11.zbuf.ZBP = 0xF8;
    db->draw11.frame.PSM = SCE_GS_PSMCT32;
    db->draw12.zbuf.ZBP = 0xF8;
    db->disp[1].display.DX += Sys.m_DispX;
    db->disp[0].display.DY += Sys.m_DispY; db->disp[1].display.DY += Sys.m_DispY;
    if (Sys.isType578()) {
        db->disp[0].display.MAGH = db->disp[1].display.MAGH = 5;
        db->disp[0].dispfb.FBW = db->disp[1].dispfb.FBW = DISPLAY_OUT_W / 64;
        db->disp[0].display.DW = db->disp[1].display.DW = DISPLAY_OUT_W * 6 - 1;
        db->disp[0].display.DH = db->disp[1].display.DH = DISPLAY_OUT_H - 1;
        db->disp[0].display.DX -= 50; db->disp[1].display.DX -= 50;
    }
}
