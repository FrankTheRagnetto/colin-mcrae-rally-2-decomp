/* gfx_move_model_textures - Makes a model and all its parts look for their pictures in another place of the video memory, so two cars can each have their own paint. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 tpage, clut; } Tex;
typedef struct { s32 f0; Tex *tex; } Mesh;
typedef struct Node {
    u8 p0[4]; struct Node *next; struct Node *child; u8 p1[4]; Mesh *mesh; u8 p2[0xA0]; u8 type;
} Node;
#define getTPage(tp, abr, x, y) ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))

static inline void move_tex(Node *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 dx, dy;
    s32 n, x, y, yb;
    u32 v, w, mode;
    Mesh *m;
    Tex *t;

    dx = arg1 << 6;
    dy = arg2 << 8;
    if (arg0->type == 0) {
        m = arg0->mesh;
        n = gfx_count_model_textures(m);
        t = m->tex;
        for (; n > 0; t++, n--) {
            v = t->tpage;
            x = (v << 6) & 0x7C0;
            y = v << 4;
            y &= 0x100;
            yb = v >> 2;
            yb &= 0x200;
            mode = v;
            y |= yb;
            /* dead stores: they only end the scheduler block and weigh the registers */
            if (x || y) w = 0;
            if (y || t || y == 3) w = 0;
            if (y > 5) w = 0;
            mode >>= 7;
            mode &= 3;
            v &= 0x600;
            if (v != 0x200) {
                t->tpage = getTPage(mode, arg3, x + dx, y + dy) | 0x200;
                w = t->clut;
                x = (w & 0x3F) << 4;
                y = w >> 6;
                t->clut = getClut(x + dx, y + dy);
            }
        }
    }
}

void gfx_move_model_textures(Node *arg0, s16 arg1, s16 arg2, s32 arg3) {
    move_tex(arg0, arg1, arg2, arg3);
    for (arg0 = arg0->child; arg0 != 0; arg0 = arg0->next) {
        gfx_move_model_textures(arg0, arg1, arg2, arg3);
    }
}
