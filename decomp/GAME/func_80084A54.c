/* car_update_wheel_dig_in - Tracks how much each wheel has been slipping on the same surface: it builds up gradually, drops at once when the slip drops, and restarts on a new surface; it adds grip as the tyre digs in. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 k; s32 r[8]; } W;
typedef struct {
    u8 p0[0x78]; W w[4]; u8 p1[0x71C]; s32 unk824[4]; s32 unk834[4]; s32 unk844[4]; s32 unk854[4];
    u8 p2[0x1E6]; s16 unkA4A[4]; u8 p3[8]; s16 unkA5A[4]; u8 p4[0x94]; u8 unkAF6; u8 p5[0xD]; u8 unkB04[4];
} C;
extern C *D_800DB1CC;
#define c D_800DB1CC
s32 math_mul_fixed(s32, s32);

void car_update_wheel_dig_in(void) {
    s32 i, v, d;

    for (i = 0; i < 4; i++) {
        if (c->unkA5A[i] != c->unkA4A[i] || c->unkB04[i] == 0 || c->unkAF6 == 0) {
            c->unk854[i] = 0;
            c->unk844[i] = 0;
        } else {
            v = c->unk824[i];
            if (v < 0) {
                v = -v;
            }
            d = v - c->unk844[i];
            if (d < 0) {
                c->unk844[i] = v;
            } else {
                c->unk844[i] += math_mul_fixed(d, c->w[i].k);
            }
            v = c->unk834[i];
            if (v < 0) {
                v = -v;
            }
            d = v - c->unk854[i];
            if (d < 0) {
                c->unk854[i] = v;
            } else {
                c->unk854[i] += math_mul_fixed(d, c->w[i].k);
            }
        }
    }
}
