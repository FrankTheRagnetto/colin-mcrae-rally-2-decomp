/* cam_move_view - Moves one camera for this tick in the way its kind needs (chase, inside, on the car or trackside), then notes how far it must be raised to stay about one metre above the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct {
    u8 p0[0x898];
    s32 f898;
    u8 p89C[0x255];
    u8 fAF1;
    u8 pAF2[0x28];
    u8 fB1A;
} Car;
typedef struct { u8 p0[2]; u8 id; u8 p3; s32 kind; s32 f8[12]; s32 f38; u8 p3C[0x10]; s32 f4C; s32 f50; } Cam;
extern s32 D_800D6EC0;
extern s32 D_800DAC4C[];
extern Car *D_800DE5D0[];
s32 math_mul_fixed(s32, s32);
void math_get_matrix_position(Vec *, s32 *);
void cam_update_on_car_view(Cam *, Frame *, u8);
void cam_update_chase_view(Cam *, void *, u8);
void cam_move_driver_head(Cam *, void *, u8);
void cam_update_cockpit_view(Cam *, void *);
void *cam_get_follow_pose(u8);
void cam_copy_car_body_pose(Frame *, u8);
void cam_follow_trackside(Cam *, void *);
s32 trk_get_ground_for_camera(Vec *, Vec *, s16 *, s16 *, s32);

void cam_move_view(Cam *c) {
    Frame m;
    Vec a;
    Vec b;
    s16 s[2];
    Car *car;
    u8 near, on; s32 id; u32 n, q, w, z;
    s32 k;
    s32 h;

    on = 0;
    if (c->f38 != 0 || c->f4C != 0) on = 1;
    id = c->id;
    n = (u8)id;
 car = D_800DE5D0[n];
 near = 0; if (car->fB1A) { if (c) k = 0; z = (u32)D_800DAC4C; z = 0; q = id & 0xFF; z = (u32)D_800DAC4C; w = q * 4; near = *(s32 *)(w + z) == 0; }
    cam_copy_car_body_pose(&m, n);
    switch (c->kind) {
    case 4:
    case 5:
    case 6:
        cam_update_chase_view(c, cam_get_follow_pose(id), near);
        break;
    case 3:
        cam_move_driver_head(c, cam_get_follow_pose(id), near || car->fAF1);
        cam_update_cockpit_view(c, cam_get_follow_pose(id));
        break;
    case 1:
    case 2:
    case 10:
        cam_update_on_car_view(c, &m, near || car->fAF1);
        break;
    case 7:
        cam_follow_trackside(c, cam_get_follow_pose(id));
        break;
    }
    if (on) {
        math_get_matrix_position(&a, c->f8);
        s[0] = 0;
        k = trk_get_ground_for_camera(&a, &b, &s[0], &s[1], D_800DE5D0[c->id]->f898); id = 0x10000; h = id - (a.y - k);
        if (h < 0) h = 0;
        if (h < c->f50) {
            h += math_mul_fixed(c->f50 - h, id - math_mul_fixed(0xCCC, D_800D6EC0));
        }
        c->f50 = h;
    } else {
        c->f50 = 0;
    }
}
