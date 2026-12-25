/* cam_start_cockpit_view - Starts the view from inside the car and places the camera at the driver's head. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z, pad; } V;
typedef struct { u8 a, b, c; } P;
typedef struct { u8 p[0x9C]; s32 x, y, z; } C;
extern C *D_800DA908[];
extern s8 D_800DA9CC[];
void cam_snap_cockpit_view(P *, void *);

void cam_start_cockpit_view(P *arg0, void *arg1, s32 arg2, s8 arg3) {
    V v;

    D_800DA9CC[arg0->a] = arg3;
    cam_snap_cockpit_view(arg0, arg1);
    if (D_800DA908[arg0->c] != NULL) {
        v.x = D_800DA908[arg0->c]->x;
        v.y = D_800DA908[arg0->c]->y;
        v.z = D_800DA908[arg0->c]->z;
    }
}
