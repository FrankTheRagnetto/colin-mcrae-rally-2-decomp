/* race_time_from_hundredths - Turns a time counted in hundredths of a second into seconds with a fraction, the form used for sums and comparisons. */
typedef int s32;
s32 race_time_from_hundredths(s32 arg0) {
    s32 t = arg0 / 100;
    s32 q = t;
    t = arg0 - q * 100;
    return (q << 16) + math_div_fixed(t << 16, 100 << 16);

}
