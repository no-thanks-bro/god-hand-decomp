/* Waits for a decision: process/leads/asm_trunc.md. With the helper of that file 90.48%, 21 of 21 instructions:
   the first result is in $f2, the game has it in $f0. Without it the compiler moves the number to $v0 and back. */
f32 RoundFloat(f32 x, f32 unit) {
    x *= 1.0f / unit;
    f32 rest = x - truncate(x);
    f32 whole = truncate(x);
    if (rest >= 0.5f) {
        return (whole + 1.0f) * unit;
    }
    return whole * unit;
}
