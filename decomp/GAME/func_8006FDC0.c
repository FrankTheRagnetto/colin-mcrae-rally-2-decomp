/* car_start_loose_panel - Makes one damaged body panel come loose: picks its hinge point for this car model, how heavily it swings and which movement it follows. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad[0xBA]; u16 flags; } Obj;
typedef struct {
    Obj *obj; s32 p4, p8; void (*fn)(); V3 ofs, pos, target, v34, v40;
    u32 on : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 id : 4; u32 rest : 24;
    s32 p50; s16 p54; s32 dist, p5C; V3 v60; s32 k6C, k70, k74; s32 pad[9];
} Cam;
typedef struct { u8 pad0[0xB4]; V3 pts[15]; V3 rel[18]; s32 p240, p244, p248, p24C; } Geo;
typedef struct { u8 pad[0xABA]; s8 slot, type; } Car;
extern Cam *D_800D6CAC[];
extern u8 D_800DA504[4];
extern Car *D_800DA540;
extern Geo *D_800DA544;
extern Cam *D_800DA548;
void car_rattle_front_panel();
void car_swing_loose_bumper();
void car_swing_loose_rear_part();
void car_swing_loose_tailgate();
void sys_fill_memory(V3 *, s32, s32);
u8 car_attach_loose_panel(s32);
void gfx_set_part_draw_flags(Obj *, s32);
s32 math_mul_fixed(s32, s32);
s32 math_vector_length(V3 *);
#define ADD(o, a, b) (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z

void car_start_loose_panel(s32 id) {
    V3 d;

    sys_fill_memory(&d, 0, 0xC);
    D_800DA548 = &D_800D6CAC[id][D_800DA540->slot];
    if (car_attach_loose_panel(id)) {
        D_800DA548->id = id;
        D_800DA548->on = 1;
        D_800DA548->b1 = 0;
        D_800DA548->b2 = 0;
        D_800DA548->b3 = 0;
        D_800DA548->obj->flags &= ~2;
        switch (id) {
        case 0:
            d.x = -D_800DA544->rel[D_800DA504[0]].x;
            d.y = D_800DA544->rel[D_800DA504[0]].y;
            d.z = 0;
            D_800DA548->p54 = 0x288;
            D_800DA548->fn = car_rattle_front_panel;
            D_800DA548->k6C = 0x10E5;
            D_800DA548->k70 = 0x1EB8;
            D_800DA548->k74 = 0x6CCC;
            gfx_set_part_draw_flags(D_800DA548->obj, 1);
            break;
        case 2:
            if (D_800DA540->type == 11) {
                d.x = 0;
                d.y = D_800DA544->rel[D_800DA504[2]].y;
                d.z = -D_800DA544->rel[D_800DA504[2]].z;
            } else if (D_800DA540->type == 9) {
                d.x = -D_800DA544->rel[D_800DA504[2]].x;
                d.y = 0;
                d.z = D_800DA544->rel[D_800DA504[2]].z;
            } else if (D_800DA540->type == 8) {
                d.x = -D_800DA544->rel[D_800DA504[2]].x;
                d.y = -D_800DA544->rel[D_800DA504[2]].y;
                d.z = 0;
            } else {
                d.x = D_800DA544->rel[D_800DA504[2]].x;
                d.y = D_800DA544->rel[D_800DA504[2]].y;
                d.z = 0;
            }
            D_800DA548->p54 = 0x288;
            D_800DA548->fn = car_swing_loose_tailgate;
            D_800DA548->k6C = 0x10E5;
            D_800DA548->k70 = 0x1EB8;
            D_800DA548->k74 = 0x6CCC;
            gfx_set_part_draw_flags(D_800DA548->obj, 1);
            break;
        case 1:
            if (D_800DA540->type == 9 || D_800DA540->type == 11) {
                d.x = D_800DA544->rel[D_800DA504[1]].x;
                d.y = 0;
                d.z = -D_800DA544->rel[D_800DA504[1]].z;
            } else {
                d.x = math_mul_fixed(D_800DA544->rel[D_800DA504[1]].x, 0x8000);
                d.y = D_800DA544->rel[D_800DA504[1]].y;
                d.z = 0;
            }
            D_800DA548->p54 = 0;
            D_800DA548->fn = car_swing_loose_bumper;
            D_800DA548->k6C = 0x10E5;
            D_800DA548->k70 = 0x1EB8;
            D_800DA548->k74 = 0x10E5;
            break;
        case 3:
            D_800DA548->b1 = 1;
            if (D_800DA540->type == 8) {
                d.x = 0;
                d.y = D_800DA544->rel[D_800DA504[3]].y;
                d.z = 0;
            } else if (D_800DA544->p248 > D_800DA544->p24C) {
                d.x = 0;
                d.y = -D_800DA544->rel[D_800DA504[3]].y;
                d.z = D_800DA544->rel[D_800DA504[3]].z;
            } else {
                d.x = 0;
                d.y = -D_800DA544->rel[D_800DA504[3]].y;
                d.z = -D_800DA544->rel[D_800DA504[3]].z;
            }
            D_800DA548->p54 = 0;
            D_800DA548->fn = car_swing_loose_rear_part;
            D_800DA548->k6C = 0x10E5;
            D_800DA548->k70 = 0x1EB8;
            D_800DA548->k74 = 0x6CCC;
            break;
        }
        ADD(&D_800DA548->pos, &d, &D_800DA544->pts[D_800DA504[id]]);
        D_800DA548->dist = math_vector_length(&D_800DA544->rel[D_800DA504[id]]);
        D_800DA548->target = D_800DA544->pts[D_800DA504[id]];
        D_800DA548->ofs = D_800DA544->rel[D_800DA504[id]];
        D_800DA548->v34.x = 0;
        D_800DA548->v34.y = 0;
        D_800DA548->v34.z = 0;
        D_800DA548->v40.x = 0;
        D_800DA548->v40.y = 0;
        D_800DA548->v40.z = 0;
        D_800DA548->v60.x = 0;
        D_800DA548->v60.y = 0;
        D_800DA548->v60.z = 0;
        D_800DA548->p50 = 0;
        D_800DA548->p5C = 0;
        D_800DA548->obj->flags &= ~2;
    }
}
