/* car_scatter_mud_in_arc - Picks a random point under a curved arc on the side of the car and puts a mud spot there, so mud builds up in the shape of spray from a wheel. (a best reading, not sure) */
typedef short s16; typedef int s32; typedef unsigned short u16; typedef unsigned int u32;
extern s16 D_80013140[];
s32 math_mul_fixed(s32, s32);
s32 rand(void);
void car_queue_mud_spot(s32, s32, s32);
#define SN(a) (D_80013140[(a) & 0xFFF] * 4)
void car_scatter_mud_in_arc(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 n, a, x, t, b, c, v; s32 k;
    s16 ang;

    n = arg7 / 2;
    a = rand() % n;
    ang = a; x = ang * arg3 / n;
    k = x * 8 / arg3 + rand() % 2;
    if (ang > 0x400) {
        a = arg4;
    } else {
        k |= ang; k <<= 12;
        #define X a | k
        if (math_mul_fixed(arg4 << 16, SN(X)) < 0) v = -math_mul_fixed(arg4 << 16, SN(X)); else v = math_mul_fixed(arg4 << 16, SN(X)); a = v >> 16;
    }
    a = rand() % (a + 1); a = arg2 + a * arg6;
    x = arg1 + (x - 16) * arg5;
    x += (rand() % 17 - 8) / (rand() % 3 + 1);
    a += (rand() % 17 - 8) / (rand() % 3 + 1);
    car_queue_mud_spot(arg0, x, a);
}
