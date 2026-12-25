/* menu_get_curve_point - Finds a point along the smooth line drawn on the main menu, given how far along it to go from start to end. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y; } P;
extern s32 D_80098D3C;
s32 math_mul_fixed(s32, s32);
#define AA a
#define BB b
void menu_get_curve_point(P *arg0, s32 arg1, P *arg2) {
    s32 m2, m3, a2, b2, x2, i, i1, i2, u, u2, u3, h00, h01, h10, h11, a, b, m, n, x, k;
    P *p0, *p1, *p2, *p3;
    if (arg1 == 0) {
        arg2->x = arg0[1].x;
        arg2->y = arg0[1].y;
        return;
    }
    if (arg1 == 0x10000) {
        arg2->x = arg0[17].x;
        arg2->y = arg0[17].y;
        return;
    }
    i = arg1 * 16 >> 16;
    i1 = i + 1; 
    u = arg1 - (i << 16) / 16;
    u = 0x10000 - u * 16;
    u2 = math_mul_fixed(u, u);
    u3 = math_mul_fixed(u, u2);
    h10 = u3 - u2 * 2 + u; h00 = u3 * 2 - u2 * 3 + 0x10000; h01 = u2 * 3 - u3 * 2; h11 = u3 - u2;
    #define H00 h00
    #define H11 h11
    #define I1 i1
    p2 = (P *)((i + 2) * 8 + (u32)arg0); p0 = (P *)((i) * 8 + (u32)arg0); p3 = (P *)((i + 3) * 8 + (u32)arg0); p1 = (P *)((I1) * 8 + (u32)arg0);
    #define P0 p0
    #define P1 p1
    #define P2 p2
    #define P3 p3
    a = (0x10000 - D_80098D3C) * (P2->x - P0->x) / 2; b = (0x10000 - D_80098D3C) * (P3->x - P1->x) / 2;
    m = math_mul_fixed(h10, b);
     x = H00 * P2->x + h01 * P1->x + m + math_mul_fixed(H11, a);
    AA = (0x10000 - D_80098D3C) * (P2->y - P0->y) / 2; BB = (0x10000 - D_80098D3C) * (P3->y - P1->y) / 2;
    m2 = math_mul_fixed(h10, BB);
     x2 = H00 * P2->y + h01 * P1->y + m2 + math_mul_fixed(H11, AA);
    arg2->x = x >> 16; arg2->y = x2 >> 16;
}
