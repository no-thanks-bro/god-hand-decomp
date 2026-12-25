/* 97.7%, 2 forms. The address of the text TABLE PARAMETER: its lui stands in both ways into the call in the game; $a1 = 15 comes before its addiu.
   Next: other forms of the first switch (default, order of the cases). */
void SdeTestItemDisp(sdeTestMenu *menu) {
    SDE_TEST_ITEM *item = 0;
    short val16 = 0;
    signed char val8 = 0;
    int x = 3;

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        item = &Sde_test_item_iss[menu->m_Item];
        break;
    case sdeTestMenu::KIND_STR:
        item = &Sde_test_item_str[menu->m_Item];
        break;
    case sdeTestMenu::KIND_SSQ:
        item = &Sde_test_item_ssq[menu->m_Item];
        break;
    }
    DebugPrintf(x, 15, 13, "-- TABLE PARAMETER --");
    switch (item->m_Edit) {
    case SDE_TEST_ITEM::EDIT_NONE:
        DebugPrintf(x, 17, 8, "NO-OPERATION");
        break;
    case SDE_TEST_ITEM::EDIT_VAL:
        if (item->m_Type == SDE_TEST_ITEM::TYPE_CHAR) {
            val8 = *(signed char *)item->m_pVal;
        } else {
            val16 = *(short *)item->m_pVal;
        }
        if (item->m_Type == SDE_TEST_ITEM::TYPE_CHAR) {
            DebugPrintf(x, 17, 8, "NOW    : %5d(%04XH)", val8, val8);
        } else {
            DebugPrintf(x, 17, 8, "NOW    : %5d(%04XH)", val16, val16);
        }
        DebugPrintf(x, 19, 8, "MIN    : %5d(%04XH)", item->m_Min, item->m_Min);
        DebugPrintf(x, 20, 8, "MAX    : %5d(%04XH)", item->m_Max, item->m_Max);
        DebugPrintf(x, 22, 13, "----- CONTROLER -----");
        DebugPrintf(x, 24, 8, "LR     : %5d(%04XH)", item->m_Step, item->m_Step);
        DebugPrintf(x, 25, 8, "LR + R1: %5d(%04XH)", item->m_StepFast, item->m_StepFast);
        DebugPrintf(x, 26, 8, "LR + { :   MIN / MAX");
        break;
    case SDE_TEST_ITEM::EDIT_FLAG:
        switch (item->m_Type) {
        case SDE_TEST_ITEM::TYPE_STR_TYPE:
        case SDE_TEST_ITEM::TYPE_SSQ_TYPE:
            DebugPrintf(x, 17, 8, "FLAG   :         %02XH", *(unsigned char *)item->m_pVal);
            break;
        default:
            DebugPrintf(x, 17, 8, "FLAG   :       %04XH", *(unsigned short *)item->m_pVal);
            break;
        }
        break;
    }
}
