/* 95.87%, 121 instructions, the original 120.
   Stuck: only the reel items at the end. The game: `lh $t2; daddu $v0,$t2; bne -1; ... jal getReelItem` and then $v0 as it is into $t2;
   ours sign-extends the result of getReelItem (sll, sra) because reelItem is an s16.
   Excluded: the same as a conditional expression among the arguments (79%, the extension stands behind both arms).
   Next idea: getReelItem returns s16 or u8 in cCoreSave.h (it loads a byte), or an inline function in front of the call that gives an s16. */
void ColiseumEmSelect::SetStatus(int isDisp) {
    if (IsOpen(m_Entry.m_No, m_Entry.m_Stage)) {
        s16 vitalMax;
        s16 vital;
        s16 heatMax;
        s16 heat;
        if (m_Entry.m_VitalItem != -1) {
            vitalMax = m_Entry.m_VitalItem * 20 + 100;
            vital = m_Entry.m_Vital;
        } else {
            vitalMax = CoreSave.getVitalMax();
            f32 rate = m_Entry.m_Vital;
            if (rate > 100.0f) {
                rate = 100.0f;
            }
            vital = (int)(rate / 100.0f * vitalMax);
        }
        if (m_Entry.m_TensionItem != -1) {
            heatMax = m_Entry.m_TensionItem * 30 + 120;
            heat = (int)m_Entry.m_HeatGage;
        } else {
            heatMax = (int)g_HeatSys.m_HeatGageMax;
            f32 rate = m_Entry.m_HeatGage;
            if (rate > 100.0f) {
                rate = 100.0f;
            }
            heat = (int)(rate / 100.0f * heatMax);
        }
        s16 reelItem = m_Entry.m_ReelItem;
        if (reelItem == -1) {
            reelItem = CoreSave.getReelItem();
        }
        m_Id.SetStatus(ColiseumEmSelectId::STATUS_OPEN, vitalMax, vital, heatMax, heat, reelItem, m_Entry.m_ReelNum);
    } else {
        m_Id.SetStatus(ColiseumEmSelectId::STATUS_LOCKED, 0, 0, 0, 0, 0, 0);
    }
}
