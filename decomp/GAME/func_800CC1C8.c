/* race_blend_dry_wet_split_times - Works out each rival's time for every section by mixing the stage's dry and wet times according to the weather there. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32; typedef signed char s8;
typedef struct { s32 t[10]; s32 a[10]; s32 b[10]; s32 c[10]; s32 xA0[2]; s32 lo, hi; } Seg;
typedef struct { s32 x0[20]; s32 p[10][16]; s32 q[10][16]; } Basis;
extern Basis *D_800E2B6C;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 race_get_final_split_number(void);

void race_blend_dry_wet_split_times(Seg *arg0, s32 *arg1) {
    s32 p1, p2, p3, p4, p5, p6, t0, t1, m, x, y, d, l1, lo, h1, hi, j, i, n, k;

    k = 0;
    d = arg0->hi - arg0->lo;
    l1 = 0x10000 - arg0->lo;
    lo = arg0->lo;
    h1 = 0x10000 - arg0->hi;
    hi = arg0->hi;
    n = race_get_final_split_number();
    for (i = 1; i <= n; i++) {
        for (j = 0; j < 16; j++) {
            p1 = math_mul_fixed(math_mul_fixed(arg0->a[i], l1), D_800E2B6C->p[i][j]);
            p2 = math_mul_fixed(math_mul_fixed(arg0->a[i], lo), D_800E2B6C->q[i][j]);
            p3 = math_mul_fixed(math_mul_fixed(arg0->c[i], h1), D_800E2B6C->p[i][j]);
            p4 = math_mul_fixed(math_mul_fixed(arg0->c[i], hi), D_800E2B6C->q[i][j]);
            p5 = math_mul_fixed(arg0->b[i], D_800E2B6C->p[i][j]);
            p6 = math_mul_fixed(arg0->b[i], D_800E2B6C->q[i][j]);
            t0 = arg0->lo + math_mul_fixed(d, arg0->t[i - 1]);
            t1 = arg0->lo + math_mul_fixed(d, arg0->t[i]);
            m = math_div_fixed(t1 + t0, 0x20000);
            x = math_mul_fixed(m, p6);
            y = math_mul_fixed(0x10000 - m, p5);
            arg1[k++] = p1 + p2 + p3 + p4 + y + x;
        }
    }
}
