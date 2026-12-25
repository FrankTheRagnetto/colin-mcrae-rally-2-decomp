/* snd_read_pitch_curve - Reads the pitch for the current revs from an engine sound curve, blending between its two nearest points. */
typedef unsigned short u16; typedef int s32;
typedef struct { s32 count; s32 min; s32 max; u16 *table; } Curve;

s32 snd_read_pitch_curve(s32 arg0, Curve *arg1) {
    s32 range = arg1->max - arg1->min;
    s32 step = range / arg1->count;
    s32 off = arg0 - arg1->min;
    s32 i = off * arg1->count / range;
    s32 frac;

    if (step > 0) {
        frac = off % step * 100 / step;
        return arg1->table[i] * (100 - frac) / 100 + arg1->table[i + 1] * frac / 100;
    }
    return arg1->table[i];
}
