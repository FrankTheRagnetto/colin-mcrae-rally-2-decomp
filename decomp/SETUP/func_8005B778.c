/* car_setup_service_model_parts - When a car is loaded for the service area, finds the pieces of its 3D model, sets their drawing order and transparency, notes the pictures for clean, cracked and broken glass, and gives it clean tyres. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 u, v; u16 clut; } Uv;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; Uv *uv; } Mesh;
typedef struct { u8 pad0[0x10]; Mesh *mesh; u8 pad14[0xA0]; u8 hidden; } Node;
typedef struct { Node *n[13]; s8 cnt[16]; Uv uv[4][7]; } Obj;
typedef struct { u16 c[14]; } Cols;
typedef struct { u16 pal[16]; Rect r[2]; } Pal;
extern Obj D_80077EC4[];
extern Cols D_80078304[];
extern s32 D_800783B4[];
extern Rect D_800783D4[];
extern Rect D_80078404[];
Node *gfx_find_node_by_part(s32, s32);
s32 gfx_get_part_draw_order(Node *);
void gfx_set_part_draw_order(Node *, s32);
void gfx_set_part_fixed_brightness(Node *, s32);
void gfx_set_part_blend_mode(Node *, s32);
void gfx_clear_part_draw_flags(Node *, s32);
void sys_fill_memory(void *, s32, s32);
void LoadImage(Rect *, Pal *);
void func_80028448(s32);

#define SETUV(o, k, a, b) m = o->n[k]->mesh; o->uv[k][1] = a; o->uv[k][5] = a; o->uv[k][6] = a; o->uv[k][2] = a; o->uv[k][0] = b; o->uv[k][3] = b; o->uv[k][4] = b; m->uv = o->uv[k]

static inline void SetClut(Mesh *m, u16 a, u16 b) {
    m->uv[2].clut = a;
    m->uv[1].clut = a;
    m->uv[5].clut = a;
    m->uv[6].clut = a;
    m->uv[0].clut = b;
    m->uv[3].clut = b;
    m->uv[4].clut = b;
}

void car_setup_service_model_parts(s32 arg0, s32 arg1, s32 arg2) {
    Uv a;
    Uv b;
    Pal pal;
    Obj *o;
    Cols *c;
    Mesh *m;
    Pal *p;
    Rect *q, *q2; s16 w, h; s32 x, y;
    u16 c0;
    u16 c1;

    D_800783B4[arg0] = arg2;
    o = &D_80077EC4[arg0];
    o->n[0] = gfx_find_node_by_part(arg2, 1);
    o->n[1] = gfx_find_node_by_part(arg2, 2);
    o->n[2] = gfx_find_node_by_part(arg2, 3);
    o->n[3] = gfx_find_node_by_part(arg2, 4);
    o->n[4] = gfx_find_node_by_part(arg2, 9);
    o->n[5] = gfx_find_node_by_part(arg2, 5);
    o->n[6] = gfx_find_node_by_part(arg2, 8);
    o->n[7] = gfx_find_node_by_part(arg2, 6);
    o->n[8] = gfx_find_node_by_part(arg2, 13);
    o->n[9] = gfx_find_node_by_part(arg2, 7);
    o->n[10] = gfx_find_node_by_part(arg2, 10);
    o->n[11] = gfx_find_node_by_part(arg2, 11);
    o->n[12] = gfx_find_node_by_part(arg2, 14);
    if (o->n[11] == 0) {
        o->n[11] = gfx_find_node_by_part(arg2, 12);
    }
    o->cnt[0] = gfx_get_part_draw_order(o->n[0]);
    o->cnt[1] = gfx_get_part_draw_order(o->n[1]);
    o->cnt[2] = gfx_get_part_draw_order(o->n[2]);
    o->cnt[3] = gfx_get_part_draw_order(o->n[3]);
    o->cnt[4] = gfx_get_part_draw_order(o->n[4]);
    o->cnt[5] = gfx_get_part_draw_order(o->n[5]);
    o->cnt[6] = gfx_get_part_draw_order(o->n[6]);
    o->cnt[7] = gfx_get_part_draw_order(o->n[7]);
    o->cnt[8] = gfx_get_part_draw_order(o->n[8]);
    o->cnt[9] = gfx_get_part_draw_order(o->n[9]);
    o->cnt[10] = gfx_get_part_draw_order(o->n[10]);
    o->cnt[11] = gfx_get_part_draw_order(o->n[11]);
    o->cnt[12] = gfx_get_part_draw_order(o->n[12]);
    gfx_set_part_draw_order(o->n[0], o->cnt[0] + 1);
    gfx_set_part_draw_order(o->n[1], o->cnt[1] + 1);
    gfx_set_part_draw_order(o->n[2], o->cnt[2]);
    gfx_set_part_draw_order(o->n[3], o->cnt[3]);
    gfx_set_part_draw_order(o->n[4], o->cnt[4] + 1);
    gfx_set_part_draw_order(o->n[5], o->cnt[5] + 1);
    gfx_set_part_draw_order(o->n[6], o->cnt[6]);
    gfx_set_part_draw_order(o->n[7], o->cnt[7] + 1);
    gfx_set_part_draw_order(o->n[8], o->cnt[8]);
    gfx_set_part_draw_order(o->n[9], o->cnt[9]);
    gfx_set_part_draw_order(o->n[10], o->cnt[10] + 1);
    gfx_set_part_draw_order(o->n[11], o->cnt[11]);
    gfx_set_part_draw_order(o->n[12], o->cnt[12] - 1);
    gfx_set_part_fixed_brightness(o->n[12], 0xFF);
    gfx_set_part_blend_mode(o->n[12], 1);
    gfx_set_part_fixed_brightness(o->n[7], 0x80);
    gfx_clear_part_draw_flags(o->n[4], 1);
    gfx_clear_part_draw_flags(o->n[11], 1);
    if (o->n[0] != 0) {
        m = o->n[0]->mesh;
        
        D_80078304[arg0].c[0] = m->uv[1].clut;
        D_80078304[arg0].c[1] = m->uv[5].clut;
        D_80078304[arg0].c[2] = m->uv[6].clut;
        D_80078304[arg0].c[3] = m->uv[2].clut;
        D_80078304[arg0].c[4] = m->uv[0].clut;
        D_80078304[arg0].c[5] = m->uv[3].clut;
        D_80078304[arg0].c[6] = m->uv[4].clut;
        a = m->uv[1];
        b = m->uv[0];
        SETUV(o, 0, a, b);
        SETUV(o, 1, a, b);
        SETUV(o, 2, a, b);
        SETUV(o, 3, a, b);
    }
    if (o->n[9] != 0) {
        m = o->n[9]->mesh;
        
        D_80078304[arg0].c[7] = m->uv[9].clut;
        D_80078304[arg0].c[8] = m->uv[10].clut;
        D_80078304[arg0].c[9] = m->uv[11].clut;
        m->uv[12].clut = D_80078304[arg0].c[7];
        m->uv[10].clut = D_80078304[arg0].c[7];
        m->uv[11].clut = D_80078304[arg0].c[7];
        m->uv[9].clut = D_80078304[arg0].c[7];
        D_80078304[arg0].c[10] = m->uv[13].clut;
        D_80078304[arg0].c[11] = m->uv[14].clut;
        D_80078304[arg0].c[12] = m->uv[17].clut;
        D_80078304[arg0].c[13] = m->uv[18].clut;
        m->uv[13].clut = D_80078304[arg0].c[10];
        m->uv[14].clut = D_80078304[arg0].c[10];
        m->uv[15].clut = D_80078304[arg0].c[10];
        m->uv[16].clut = D_80078304[arg0].c[10];
        m->uv[17].clut = D_80078304[arg0].c[12];
        m->uv[18].clut = D_80078304[arg0].c[12];
        m->uv[19].clut = D_80078304[arg0].c[12];
        m->uv[20].clut = D_80078304[arg0].c[12];
    }
    if (o->n[12] != 0) {
        m = o->n[12]->mesh;
        c0 = m->uv[7].clut;
        c1 = m->uv[8].clut;
p = &pal; sys_fill_memory(p, 0, 0x20);

q = D_800783D4; q += arg0;
w = 16; h = 1;

pal.r[0].x = (c0 & 0x3F) << 4; pal.r[0].y = c0 >> 6;  p->r[0].w = w; do {p->r[0].h = h;
} while (0);
pal.r[1].x = (c1 & 0x3F) << 4; pal.r[1].y = c1 >> 6; p->r[1].w = w; p->r[1].h = h;
*q = pal.r[0];
D_80078404[arg0] = pal.r[1];
LoadImage(q, p);do {
LoadImage(&D_80078404[arg0], p);
 } while (0);
        func_80028448(0);
    }
    if (o->n[0] != 0 && o->n[0]->hidden == 0 && o->n[0]->mesh != 0) {
        SetClut(o->n[0]->mesh, D_80078304[arg0].c[3], D_80078304[arg0].c[4]);
    }
    if (o->n[1] != 0 && o->n[1]->hidden == 0 && o->n[1]->mesh != 0) {
        SetClut(o->n[1]->mesh, D_80078304[arg0].c[0], D_80078304[arg0].c[4]);
    }
    if (o->n[2] != 0 && o->n[2]->hidden == 0 && o->n[2]->mesh != 0) {
        SetClut(o->n[2]->mesh, D_80078304[arg0].c[3], D_80078304[arg0].c[4]);
    }
    if (o->n[3] != 0 && o->n[3]->hidden == 0 && o->n[3]->mesh != 0) {
        SetClut(o->n[3]->mesh, D_80078304[arg0].c[0], D_80078304[arg0].c[4]);
    }
}
