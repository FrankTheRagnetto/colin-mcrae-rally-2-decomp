/* cam_start_trackside_view - Starts filming from a chosen trackside camera, deciding at once whether the car is near enough to be followed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z, w; } V;
typedef struct { s16 f0; s16 type; u8 p0[0x18]; s32 n[3]; s32 x, y, z; u8 p1[0xC]; s32 r; u8 p2[0x28]; } E;
typedef struct { u8 id; u8 f1; u8 car; } O;
typedef struct { u8 p[0xABA]; u8 b; } C;
extern u8 D_800DADA4[];
extern u8 D_800DADA8[];
extern s32 D_800DADE4[];
extern s32 D_800DADF4[];
extern s32 D_800DAE14[];
extern s32 D_800DAEB4[];
extern E *D_800DAEC4;
void math_get_matrix_position(void *, void *);
C *car_get(u8);
void cam_start_on_car_view(O *, void *, u8, s32);
s32 math_get_vector_length(V *);
s32 math_dot_product(V *, s32 *);
void cam_snap_trackside_aim(O *, void *);

void cam_start_trackside_view(O *arg0, void *arg1, s32 arg2) {
    V d;
    V pos;
    E *e;
    s32 id;
    u16 type;

    id = arg0->id;
    D_800DAEB4[id] = arg2;
    e = &D_800DAEC4[arg2];
    type = e->type;
    if ((u32)((u16)type - 0x3F5) < 0x16) {
        cam_start_on_car_view(arg0, arg1, car_get(arg0->car)->b, 1);
        return;
    }
    if ((s16)type < -0x3F5) {
        if ((s16)type >= -0x40B) {
            cam_start_on_car_view(arg0, arg1, car_get(arg0->car)->b, 2);
            return;
        }
    }
    {
        math_get_matrix_position(&pos, arg1);
        D_800DADE4[(u8)id] = 0;
        D_800DAE14[(u8)id] = 0;
        d.x = pos.x - e->x;
        d.y = pos.y - e->y;
        d.z = pos.z - e->z;
        D_800DADA8[(u8)id] = math_get_vector_length(&d) < e->r || (math_dot_product(&d, e->n) < 0 && e->r > 0);
        D_800DADA4[(u8)id] = D_800DADA8[(u8)id];
        cam_snap_trackside_aim(arg0, arg1);
        D_800DADF4[(u8)id] = 0;
    }
}

