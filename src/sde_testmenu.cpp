#include "sde_testmenu.h"
#include "cAdxTest.h"
#include <string.h>

cAdxTest *Sde_adx_test = 0;
sdeTestMenu Sde_test_menu;

void SdeTestMenuInit() {
    sdeTestMenu *menu = &Sde_test_menu;

    memset(&Sde_test_menu, 0, sizeof(sdeTestMenu));
    menu->m_End = 1;
    menu->m_Mode = sdeTestMenu::MODE_ISS;
    menu->m_StrPage = 0;
    menu->m_Kind = sdeTestMenu::KIND_ISS;
    menu->field_0x08 = 0;
    strcpy(menu->m_Path[0], "D:/PS2/");
    strcpy(menu->m_Path[1], "D:/PS2/");
    strcpy(menu->m_Path[2], "D:/PS2/");
    menu->m_BlkMax[sdeTestMenu::KIND_ISS] = SDE_ISS_BLK_MAX;
    menu->m_BlkMax[sdeTestMenu::KIND_STR] = SDE_STR_BLK_MAX;
    menu->m_BlkMax[sdeTestMenu::KIND_SSQ] = SDE_SSQ_BLK_MAX;
    for (int i = 0; i < 32; i++) {
        menu->field_0x5c[0][i] = 4;
        menu->field_0x5c[1][i] = 4;
    }
}

void SdeTestMenuSelect(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & (sdeTestMenu::KEY_SELECT | sdeTestMenu::KEY_CIRCLE)) {
        switch (menu->m_Mode) {
        case sdeTestMenu::MODE_ISS:
            menu->m_Kind = sdeTestMenu::KIND_ISS;
            break;
        case sdeTestMenu::MODE_STR:
            menu->m_Kind = sdeTestMenu::KIND_STR;
            break;
        case sdeTestMenu::MODE_SSQ:
            menu->m_Kind = sdeTestMenu::KIND_SSQ;
            break;
        case sdeTestMenu::MODE_EFX:
            SdeTestEfxInit(menu);
            break;
        case sdeTestMenu::MODE_VOL:
            break;
        case sdeTestMenu::MODE_ADX:
            if (Sde_adx_test == 0) {
                Sde_adx_test = new cAdxTest;
                if (Sde_adx_test) {
                    menu->m_End = 0;
                }
            }
            return;
        }
        if (SdeTestBlkSearch(menu, menu->m_BlkNo[menu->m_Kind], 1) >= 0) {
            menu->m_End = 0;
        }
    } else {
        if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
            menu->m_Mode--;
        }
        if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
            menu->m_Mode++;
        }
        if (menu->m_Mode < 0) {
            menu->m_Mode = sdeTestMenu::MODE_MAX - 1;
        }
        if (menu->m_Mode >= sdeTestMenu::MODE_MAX) {
            menu->m_Mode = 0;
        }
        SdeTestMenuDisp(menu);
    }
}

void SdeTestMenuMain(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & sdeTestMenu::KEY_START) {
        menu->m_End = 1;
        if (Sde_adx_test) {
            delete Sde_adx_test;
            Sde_adx_test = 0;
        }
        return;
    }
    switch (menu->m_Mode) {
    case sdeTestMenu::MODE_ISS:
        SdeTestIss(menu);
        break;
    case sdeTestMenu::MODE_STR:
        SdeTestStr(menu);
        break;
    case sdeTestMenu::MODE_SSQ:
        SdeTestSsq(menu);
        break;
    case sdeTestMenu::MODE_EFX:
        SdeTestEfx(menu);
        break;
    case sdeTestMenu::MODE_VOL:
        SdeTestVol(menu);
        break;
    case sdeTestMenu::MODE_ADX:
        Sde_adx_test->move(menu);
        break;
    }
    if (menu->m_End) {
        if (Sde_adx_test) {
            delete Sde_adx_test;
            Sde_adx_test = 0;
        }
    }
}

signed char Sde_test_menu_line[] = {2, 3, 4, 5, 6, 7, 8, 9, 10};
short Sde_test_menu_frame[][2] = {{160, 130}, {376, 130}, {376, 156}, {160, 156}, {160, 130}};

void SdeTestMenuDisp(sdeTestMenu *menu) {
    short pos[4][2] = {{176, 44}, {360, 44}, {176, 108}, {360, 108}};
    int y;

    DebugPrintf(21, 4, 8, "- SOUND TEST MODE MENU -");
    DebugPrintf(21, 6, 8, "  ISS  - I.S.S. PLAY");
    DebugPrintf(21, 7, 8, "  STR  - STREAM PLAY");
    DebugPrintf(21, 8, 8, "  SSQ  - S.SEQ  PLAY");
    DebugPrintf(21, 9, 8, "  EFX  - EFFECT EDIT");
    DebugPrintf(21, 10, 8, "  VOL  - SYSTEM VOLUME");
    DebugPrintf(21, 11, 8, "  ADX  - ADX PLAY");
    DebugPrintf(21, 17, 8, " ENTER -> } or SELECT");
    DebugPrintf(21, 18, 8, " EXIT  -> START");
    DebugPrintf(21, 21, 8, "RD9 SOUND DRIVER PROGRAM");
    DebugPrintf(31, 22, 8, "%s", "Version 1.100");
    DebugPrintf(21, 24, 8, "LAST UPDATE : %s", "2004/04/22");
    y = Sde_test_menu_line[menu->m_Mode] + 4;
    DebugPrintf(21, y, 12, ">");
    DebugPrintf(45, y, 12, "<");
    DrawLine(160, 28, 376, 28, 0x805C0000, 0);
    DrawLine(160, 42, 376, 42, 0x805C0000, 0);
    y *= 8;
    pos[1][1] = pos[0][1] = y;
    pos[3][1] = pos[2][1] = y + 8;
    DrawRect(pos, 0x80006060, 0);
    DrawLines(Sde_test_menu_frame, 5, 0x80808080, 0);
}

/* GUESS: nothing calls this function, all that is left of it in the game is its text */
void SdeTestNoDisp(short x, short y, int no) {
    DebugPrintf(x, y, 8, "%02d", no);
}
