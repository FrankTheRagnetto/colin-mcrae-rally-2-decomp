/* gfx_create_light - Creates a light in the 3D scene with its kind, colour, place and direction, attaches it to an object of the scene and switches it on. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 x0, x4, x8, xC; Rect rect; u8 x18; u8 x19; u8 p1A[2]; s32 index; } Win;
typedef struct { s32 head; s32 count; } List;
extern List D_8004B2C8;
extern u8 D_8004B330[];
Win *sys_alloc_memory(s32);
void sys_list_add_first(List *, Win *);
void gfx_aim_light(Win *, s32, u8 *, Rect *);
s32 gfx_create_scene_node(s32);
void gfx_set_node_content(s32, s32, Win *);
void gfx_switch_light(s32, s32);

s32 gfx_create_light(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, Rect *arg5, s32 arg6) {
    Win *w;
    s32 r;

    w = sys_alloc_memory(0x20);
    if (w == 0) {
        return 0;
    }
    sys_list_add_first(&D_8004B2C8, w);
    w->x19 = arg0;
    w->x4 = arg1;
    w->x8 = arg2;
    w->xC = arg3;
    w->rect = *arg5;
    w->index = D_8004B2C8.count - 1;
    gfx_aim_light(w, arg4, D_8004B330, arg5);
    r = gfx_create_scene_node(arg6);
    gfx_set_node_content(r, 1, w);
    gfx_switch_light(r, 1);
    return r;
}
