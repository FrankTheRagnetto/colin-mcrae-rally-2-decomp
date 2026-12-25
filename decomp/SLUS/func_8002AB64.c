/* gfx_queue_sprite - Adds a flat picture placed in the 3D world (raindrop, snowflake, smoke, firework) to the list to draw, turned, mirrored, tinted and darkened as asked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } C;
typedef struct { s16 x, y; } P;
typedef struct { V pos; s32 x0, y0, x1, y1; C col; s32 ang; } In;
typedef struct { V pos; s32 tex; P p[4]; C col; } Out;
extern s16 D_80013140[];
extern u32 D_80049C74;
extern Out *D_80049C78;
extern u32 D_80049C7C;
s32 gfx_get_capped_direct_light(void);
s32 math_mul_fixed(s32, s32);
static inline s32 icos(s16 a) { return D_80013140[(a + 0x400) & 0xFFF] * 4; }
static inline s32 isin(s16 a) { return D_80013140[a & 0xFFF] * 4; }
void gfx_queue_sprite(In *arg0, s32 arg1) {
    Out *o;
    s32 a, b, c, d, cs, sn, l;
    if (arg1 != 0 && D_80049C74 < D_80049C7C) {
        o = &D_80049C78[D_80049C74++];
        o->p[0].x = arg0->x0 / 512;
        o->p[0].y = arg0->y0 / 512;
        o->p[1].x = arg0->x1 / 512;
        o->p[1].y = arg0->y0 / 512;
        o->p[2].x = arg0->x0 / 512;
        o->p[2].y = arg0->y1 / 512;
        o->p[3].x = arg0->x1 / 512;
        o->p[3].y = arg0->y1 / 512;
        if (arg0->ang & 0x10000) {
            o->p[0].x = -o->p[0].x;
            o->p[1].x = -o->p[1].x;
            o->p[2].x = -o->p[2].x;
            o->p[3].x = -o->p[3].x;
        }
        if ((s16)arg0->ang != 0) {
{sn = D_80013140[(s16)arg0->ang & 0xFFF] * 4; cs = D_80013140[((s16)arg0->ang + 0x400) & 0xFFF] * 4;
            a = o->p[0].x;
            b = o->p[1].x;
            c = o->p[2].x;
            d = o->p[3].x;
            o->p[0].x = math_mul_fixed(a, cs) - math_mul_fixed(o->p[0].y, sn);
            o->p[0].y = math_mul_fixed(a, sn) + math_mul_fixed(o->p[0].y, cs);
            o->p[1].x = math_mul_fixed(b, cs) - math_mul_fixed(o->p[1].y, sn);
            o->p[1].y = math_mul_fixed(b, sn) + math_mul_fixed(o->p[1].y, cs);
            o->p[2].x = math_mul_fixed(c, cs) - math_mul_fixed(o->p[2].y, sn);
            o->p[2].y = math_mul_fixed(c, sn) + math_mul_fixed(o->p[2].y, cs);
            o->p[3].x = math_mul_fixed(d, cs) - math_mul_fixed(o->p[3].y, sn);
            o->p[3].y = math_mul_fixed(d, sn) + math_mul_fixed(o->p[3].y, cs);
        }}
        o->pos.x = arg0->pos.x;
        o->pos.y = arg0->pos.y;
        o->pos.z = arg0->pos.z;
        o->col = arg0->col;
        if (o->col.a == 255) o->col.a = 0;
        else o->col.a = 1;
        if (arg0->ang & 0x20000) {
            l = gfx_get_capped_direct_light();
            o->col.r = math_mul_fixed(l, arg0->col.r);
            o->col.g = math_mul_fixed(l, arg0->col.g);
            o->col.b = math_mul_fixed(l, arg0->col.b);
            o->col.a |= 2;
        }
        o->tex = arg1;
    }
}
