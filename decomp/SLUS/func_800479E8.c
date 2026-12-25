/* menu_step_slide - Moves one on-screen slide or fade on by one step and gives its present value: steady, slowing down, speeding up, or ending with a small wobble. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 mode; s8 amp; u8 p[2]; u32 len; s32 base; s32 end; s32 idle; s32 x14, x18; s32 scale; s32 x20; s32 delay; u32 pos; } Anim;
extern s8 D_8004C4B0[];
extern Anim D_8004C4C4[];

static inline s32 tab(s8 *q, s32 k, s32 t, Anim *a) {
    return a->amp * q[t - k];
}

s32 menu_step_slide(u8 arg0) {
    Anim *a = &D_8004C4C4[arg0];
    u32 m;
    s32 r, v;
    u32 t, n;
    s8 *q;

    m = a->len;
    if (a->pos < m) {
        m = a->pos;
    }
    if (a->delay != 0) {
        a->delay--;
        return a->idle;
    }
    switch (a->mode) {
    case 0:
        r = m & 0xFF;
        break;
    case 1:
        t = m & 0xFF;
        if (t <= a->len - 17) {
            n = t + 17;
            r = a->len - n;
        } else {
            r = tab(D_8004C4B0, a->len - 16, t, a);
            a->scale = 0x1000;
        }
        break;
    case 2:
        v = a->len - (m & 0xFF);
        r = v * (v + 1) / 2;
        break;
    case 3:
        v = m & 0xFF;
        r = v * (v + 1) / 2;
        break;
    case 4:
        t = m & 0xFF;
        if (t > a->len - 17) {
            r = tab(D_8004C4B0, a->len - 16, t, a);
            a->scale = 0x1000;
        } else {
            n = t + 17;
            v = a->len - n;
            r = v * (v + 1) / 2;
        }
        break;
    case 5:
        r = a->end;
        break;
    default:
        return a->end;
    }
    if (a->pos < a->len + 3) {
        a->pos++;
    }
    if (a->mode != 1 && a->pos >= a->len) {
        a->mode = 5;
        return a->end;
    }
    return a->base + r * a->scale / 4096;
}
