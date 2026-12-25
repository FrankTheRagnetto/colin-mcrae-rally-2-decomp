/* race_split_sections_by_weather - Works out how much of each timed section lies before, during and after the stretch where the weather changes. */
typedef int s32;
typedef struct { s32 frac[10], before[10], mid[10], after[10]; s32 lo, hi; } Seg;
s32 math_div_fixed(s32, s32);
s32 race_get_timing_point_position(s32);
s32 race_get_final_split_number(void);

void race_split_sections_by_weather(Seg *arg0) {
    s32 total, sum, n;
    s32 j, i, len, a, b, first, last;

    n = race_get_final_split_number();
    for (j = 1; j <= n; j++) {
        if (arg0->lo >= race_get_timing_point_position(j - 1) && arg0->lo < race_get_timing_point_position(j)) first = j;
        if (arg0->hi > race_get_timing_point_position(j - 1) && arg0->hi <= race_get_timing_point_position(j)) last = j;
    }
    sum = 0;
    total = arg0->hi - arg0->lo;
    arg0->frac[0] = 0;
    for (i = 1; i <= n; i++) {
        len = race_get_timing_point_position(i) - race_get_timing_point_position(i - 1);
        if (i < first) a = len;
        if (i == first) a = arg0->lo - race_get_timing_point_position(i - 1);
        if (i > first) a = 0;
        if (i < last) b = 0;
        if (i == last) b = race_get_timing_point_position(i) - arg0->hi;
        if (i > last) b = len;
        arg0->before[i] = math_div_fixed(a, len);
        arg0->after[i] = math_div_fixed(b, len);
        sum += len - (a + b);
        arg0->mid[i] = 0x10000 - (arg0->before[i] + arg0->after[i]);
        if (total == 0) {
            arg0->frac[i] = 0;
        } else {
            arg0->frac[i] = math_div_fixed(sum, total);
        }
    }
}
