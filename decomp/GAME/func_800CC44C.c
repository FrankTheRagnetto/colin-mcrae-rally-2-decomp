/* race_randomise_rival_split_times - Makes the rivals' section times vary a little at random, with bigger swings on the first difficulty setting and smaller ones on the third. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
s32 race_get_final_split_number(void);
u8 race_get_difficulty(void);
u8 race_is_super_special_stage(void);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 rand(void);

void race_randomise_rival_split_times(s32 (*arg0)[16]) {
    s32 x[10];
    s32 y[10];
    s32 *p;
    s32 n, i, j, k, r, a, b, c, d, e, g, t;

    n = race_get_final_split_number();
    switch (race_get_difficulty()) {
    case 0:
        r = 0x19999;
        break;
    case 1:
        r = 0x10000;
        break;
    case 2:
        r = 0xA8F5;
        break;
    }
    if (!race_is_super_special_stage()) {
        k = math_mul_fixed(r, 0x30000);
        x[n] = r;
        x[1] = k;
        for (i = 2; i < n; i++)
            x[i] = x[1] - math_mul_fixed((i - 1) << 16, math_div_fixed(x[1] - r, (n - 1) << 16));
    } else {
        k = math_mul_fixed(r, 0x8000);
    }
    for (j = 0; j < 16; j++) {
        a = 0;
        b = a;
        i = 1;
        if (i <= n) {
        p = (s32 *)(j * 4 + (u32)arg0);
        do {
            a += *p;
            b += *p;
            d = math_mul_fixed(math_mul_fixed(k, math_div_fixed(*p, 100 << 16)), 2 << 16);
            t = math_mul_fixed(math_div_fixed(rand() << 16, 0x7FFF0000), d);
            e = t - math_div_fixed(d, 2 << 16);
            if (!race_is_super_special_stage()) {
                c = math_mul_fixed(math_div_fixed(x[i], 100 << 16), b);
                y[i] = c;
                g = (a + e) - (b + c);
                if (g > 0)
                    e -= g;
                g = (a + e) - (b - c);
                if (g < 0)
                    e -= g;
            }
            a += e;
            *p += e;
            i++;
            p += 16;
        } while (i <= n);
        }
    }
}
