/* gfx_init_fireworks - Prepares the fireworks of the championship finale: room for the rockets, the two spark shapes, the directions of a burst and the four launching spots. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C; s16 f20; u32 b16 : 1; u32 b17 : 1; } Shape;
typedef struct { u8 pad[0x2E8]; s8 f2E8; u8 p2[3]; s32 f2EC; u8 p3[0x39C - 0x2F0]; } Car;
extern s16 D_80013140[];
extern Car *D_800D6FE4;
extern u8 D_800D6FE8;
extern s32 D_800D6FEC;
extern Shape *D_800D6FF0;
extern Shape *D_800D6FF4;
extern Vec **D_800D6FF8;
extern Vec D_800D6FFC;
extern Vec D_800DB7D4[4];
extern s32 D_800DEAA0;
s32 gfx_free_fireworks(void);
void *sys_alloc_memory(s32);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
void sys_register_cleanup(s32 (*)(void), s32);

#define ANG(d) ((s16)((d) / 360 >> 4))
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
static __inline__ void Set(Vec *v, s32 x, s32 y, s32 z) { v->x = x; v->y = y; v->z = z; }

static __inline__ void Init(Shape *s) {
    s->f20 = 0;
        s->fC = -0x8000;
        s->f10 = 0x8000;
        s->f14 = 0x8000;
        s->f18 = -0x8000;
        s->b16 = 0;
        s->b17 = 0;
}

void gfx_init_fireworks(u8 arg0) {
    s32 i, j;
    s32 da, db, a, b, a0, b0;

    D_800D6FE8 = arg0;
    if (arg0) {
        D_800D6FE4 = sys_alloc_memory(D_800D6FE8 * 0x39C);
        D_800D6FF0 = sys_alloc_memory(0x24);
        D_800D6FF4 = sys_alloc_memory(0x24);
        D_800D6FF8 = sys_alloc_memory(0xC);
        for (i = 0; i < 3; i++) {
            D_800D6FF8[i] = sys_alloc_memory(0x24);
        }
        for (i = 0; i < D_800D6FE8; i++) {
            Car *c = &D_800D6FE4[i];
            c->f2E8 = 0;
            c->f2EC = 0;
        }
        Init(D_800D6FF0);
        *D_800D6FF4 = *D_800D6FF0;
        D_800D6FF4->fC = -0x6000;
        D_800D6FF4->f10 = 0x6000;
        D_800D6FF4->f14 = 0x6000;
        D_800D6FF4->f18 = -0x6000;
        da = math_div_fixed(0x5A0000, 0x30000);
        db = math_div_fixed(0x5A0000, 0x30000);
        a0 = math_mul_fixed(da, 0x8000);
        b0 = math_mul_fixed(db, 0x8000);
        a = a0;
        b = b0;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                D_800D6FF8[i][j].x = math_mul_fixed(SIN(ANG(a)), SIN(ANG(b)));
                D_800D6FF8[i][j].y = COS(ANG(b));
                D_800D6FF8[i][j].z = math_mul_fixed(COS(ANG(a)), SIN(ANG(b)));
                b += db;
            }
            b = b0;
            a += da;
        }
    }
    Set(&D_800DB7D4[0], 0x5B50000, 0x20000, 0xC20000);
    Set(&D_800DB7D4[1], 0x5B50000, 0x20000, 0xCE0000);
    Set(&D_800DB7D4[2], 0x5B50000, 0x20000, 0xDA0000);
    Set(&D_800DB7D4[3], 0x5B50000, 0x20000, 0xE60000);
    D_800D6FEC = D_800DEAA0;
    for (i = 0; i < 4; i++) {
        D_800DB7D4[i].x += D_800D6FFC.x;
        D_800DB7D4[i].y += D_800D6FFC.y;
        D_800DB7D4[i].z += D_800D6FFC.z;
    }
    sys_register_cleanup(gfx_free_fireworks, 0);
}
