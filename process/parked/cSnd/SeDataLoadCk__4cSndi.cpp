/* SeDataLoadCk__4cSndi: 93%, one version tried. The arguments of the second GetSeData are set again in the game. */
int cSnd::SeDataLoadCk(int no) {
    if (no != -1 && GetSeData(no)->m_Id != cSeData::ID_NONE) {
        return GetSeData(no)->IsAlive();
    }
    return 1;
}
