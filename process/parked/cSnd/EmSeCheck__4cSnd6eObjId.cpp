/* EmSeCheck__4cSnd6eObjId: 56%, one version tried. The larger of the two numbers is `slt; movn` into a copy of id made before the call; the test here gives slti and movz. */
int cSnd::EmSeCheck(eObjId id) {
    int seId = GetSeId(id);
    int want = id;
    if (seId > 0) {
        want = seId;
    }
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        if (GetSeData(EmDataNo[i])->IsAlive() && GetSeData(EmDataNo[i])->m_Id == want && GetSeData(EmDataNo[i])->IsRelease() != 1) {
            return EmDataNo[i];
        }
    }
    return -1;
}
