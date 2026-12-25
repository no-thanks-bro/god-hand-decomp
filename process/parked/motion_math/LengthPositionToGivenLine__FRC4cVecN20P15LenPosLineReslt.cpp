/* 98.67%, 149 of 150 instructions. Stuck: the game copies the address of the result of `a - pos` ($s1) to $v0 at 0x90, in front of the test for the shorter length,
   and reads through $v0 at 0xBC; ours reads through $s1.
   Excluded: the shorter length as if, if / else, ?: and inline function; magnitude() or capVu0Length(); magnitudeSq(); the square root in two statements; the search (2 minutes).
   Next: another form of `b - a` in the square root, whose temporary uses that address. */
f32 LengthPositionToGivenLine(const cVec &pos, const cVec &a, const cVec &b, LenPosLineReslt *result) {
    f32 lengthA = (a - pos).magnitude();
    f32 lengthB = (b - pos).magnitude();
    f32 length = lengthA < lengthB ? lengthA : lengthB;
    f32 far = sqrtf(capVu0LengthSq(b - a) + length * length);
    cVec dir = GetDirPointToLine(a, b, pos);
    dir = dir.normalize();
    f32 height = dir.dot(a - pos);
    if (far <= lengthA || far <= lengthB) {
        if (result != NULL) {
            *result = lengthA < lengthB ? LEN_POS_LINE_START : LEN_POS_LINE_END;
        }
        return length;
    }
    if (result != NULL) {
        *result = LEN_POS_LINE_ENDETWEEN;
    }
    return height;
}
