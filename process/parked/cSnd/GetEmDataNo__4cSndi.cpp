/* GetEmDataNo__4cSndi: 54%, one version tried. Like EmSeCheck: `slt; movn` against slti. */
int cSnd::GetEmDataNo(int id) {
    int seId = GetSeId(id);
    int want = id;
    if (seId > 0) {
        want = seId;
    }
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        if (GetSeData(EmDataNo[i])->IsFree() != 1 && GetSeData(EmDataNo[i])->m_Id == want && GetSeData(EmDataNo[i])->IsRelease() != 1) {
            return EmDataNo[i];
        }
    }
    return -1;
}
