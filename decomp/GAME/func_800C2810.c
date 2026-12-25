/* snd_is_in_curve_range - Says whether the revs (or speed) fall in the range where a given engine sample is meant to be heard. */
typedef int s32;
typedef struct { s32 unk0; s32 min; s32 max; } Range;

s32 snd_is_in_curve_range(s32 arg0, Range *arg1) {
    if (arg0 < arg1->min) {
        return 0;
    }
    return arg0 <= arg1->max;
}
