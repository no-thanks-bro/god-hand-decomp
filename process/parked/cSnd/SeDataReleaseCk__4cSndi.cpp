/* SeDataReleaseCk__4cSndi: 52%, one version tried. The 1 lives in $s2 over the calls and is the result as well (movn): one variable for both. */
int cSnd::SeDataReleaseCk(int no) {
    if (GetSeData(no)->IsFree() == 1) {
        return 1;
    }
    return GetSeData(no)->IsRelease() ? 0 : 1;
}
