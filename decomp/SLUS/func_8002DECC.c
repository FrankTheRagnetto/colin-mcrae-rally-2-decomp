/* gfx_create_scene_root - Creates the top object of a 3D scene, the one everything else hangs from and that is never hidden for being out of sight. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad[0xBA]; u16 flags; } Obj;
extern Obj **D_80049CF4;
Obj *gfx_create_scene_node(s32);

Obj *gfx_create_scene_root(void) {
    Obj *o = gfx_create_scene_node(0);
    Obj **p = D_80049CF4;

    *p = o;
    o->flags |= 0x20;
    return *p;
}
