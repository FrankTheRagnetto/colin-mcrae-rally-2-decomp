/* menu_measure_route_length - Adds up the length of a stage's road and splits it into whole kilometres, or miles, and one rounded decimal. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { V pos; s32 rest[4]; } R;
typedef struct { R *r; s32 n; s32 len; s32 pad[4]; u8 unk1C, unk1D; } A;
u8 hud_is_speed_in_mph(void);
s32 math_vector_length(V *);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);

void menu_measure_route_length(A *arg0) {
    V d;
    R *p, *q;
    u8 b[3];
    s32 i, v, sum;

    sum = 0;
    for (i = 1; i < arg0->n; i++) {
        p = &arg0->r[i - 1];
        q = &arg0->r[i];
        d.x = p->pos.x - q->pos.x;
        d.y = p->pos.y - q->pos.y;
        d.z = p->pos.z - q->pos.z;
        sum += math_vector_length(&d);
    }
    arg0->len = sum;
    v = math_div_fixed(sum, 0x03E80000);
    if (hud_is_speed_in_mph()) {
        v = math_div_fixed(v, 0x19C28);
    }
    b[0] = v >> 16;
    v -= b[0] << 16;
    for (i = 1; i < 3; i++) {
        v = math_mul_fixed(v, 0xA0000);
        b[i] = v >> 16;
        v -= b[i] << 16;
        if (b[i] >= 10) {
            b[i] = 9;
        }
    }
    if (b[2] >= 5) {
        b[1]++;
        if (b[1] >= 10) {
            b[1] = 0;
            b[0]++;
        }
    }
    arg0->unk1C = b[0];
    arg0->unk1D = b[1];
}
