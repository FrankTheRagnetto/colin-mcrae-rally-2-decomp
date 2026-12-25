/* ai_update_rival_wheel_slip - Keeps a running memory of how much each wheel of a rival has been slipping on the same surface, used to change its grip on loose ground. (a best reading, not sure) */
#define AND &&
#define OROR ||
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 k; s32 p[8]; } Whl;
typedef struct {
    u8 p0[0x78]; Whl w[6]; u8 p1[0x824 - 0x150];
    s32 f824[4], f834[4], f844[4], f854[4]; u8 p2[0xA4A - 0x864];
    s16 fA4A[8]; s16 fA5A[8]; u8 p3[0xAF6 - 0xA6A]; u8 fAF6; u8 p4[0xB04 - 0xAF7]; u8 fB04[8];
} Car;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);

void ai_update_rival_wheel_slip(void) {
    s32 i, v, d, a, b;

do {    for (i = 4; i >= 0; i -= 2) {
        if (D_800DB1CC->fA5A[i] != D_800DB1CC->fA4A[i] OROR D_800DB1CC->fB04[i] == 0 OROR D_800DB1CC->fAF6 == 0) {
            D_800DB1CC->f844[i] = D_800DB1CC->f854[i] = 0;
        } else {
            v = D_800DB1CC->f824[i];
            if (v < 0) v = -v;
            d = v - D_800DB1CC->f844[i];
            if (d < 0) {
                D_800DB1CC->f844[i] = v;
            } else {
                D_800DB1CC->f844[i] += math_mul_fixed(d, D_800DB1CC->w[i].k);
            }
            v = D_800DB1CC->f834[i];
            if (v < 0) v = -v;
            d = v - D_800DB1CC->f854[i];
            if (d < 0) {
                D_800DB1CC->f854[i] = v;
            } else {
                D_800DB1CC->f854[i] += math_mul_fixed(d, D_800DB1CC->w[i].k);
            }
        }
    }
} while (0); { s32 c, e; Car *p = D_800DB1CC; a = p->f854[1]; b = p->f854[3]; c = a; e = b; if (p AND a) d = 0; do { p->f854[0] = a; } while (0); p->f844[0] = c; p->f854[2] = b; p->f844[2] = e; }

}
