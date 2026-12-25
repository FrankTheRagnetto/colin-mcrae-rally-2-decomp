/* gfx_prepare_model_file - Makes a 3D file just read from disc ready to use: joins up its parts, adjusts the pictures' colours, lights the scenery and files away the placed objects and track squares. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 m[4][3]; } Mat;
typedef struct { s32 p0; s32 r, g, b; } Light;
typedef struct { u16 tpage, id; } Tex;
typedef struct { u16 nTex, nNode, nMesh, nSpr, nPrim, nAnim, pC, pE; s32 size10, size14; } Hdr;
typedef struct { s32 a; s32 b; u8 p8[8]; } Lod;
typedef struct { s32 p0; Tex *tex; s32 size; u8 pC[0x10]; Lod lod[3]; } Mesh;
typedef struct { s32 a; s32 b; u8 p8, on, pA, pB; } SLod;
typedef struct { u8 p0[0xA]; u16 fA; u8 pC[4]; } Quad;
typedef struct { u16 n, p2; Quad *q; } List;
typedef struct { Tex *tex; s32 size; s32 f8; s32 pC; s32 p10; SLod lod[1]; } Spr;
typedef struct { s32 p0; s32 f4, f8, fC, f10; u8 p14[0x94]; s32 fA8; u8 pAC[0x10]; } Node;
typedef struct { u8 p0[0x10]; s32 f10; u32 col; } Prim;
typedef struct { u8 p0[8]; s32 spr; s32 fC, f10; u8 p14[8]; } Anim;
typedef struct { u16 tpage, old; Tex *tex; } Pal;
void CatPrim(void *, s32);
extern u8 D_80049A58[];
extern u8 D_80049A5C;
extern u8 D_80049E7C;
extern s32 D_80049E80;
extern u8 D_80049E8A;
extern u8 D_80049E8B;
extern Hdr *D_80049E8C;
extern s32 D_80049E98;
extern u8 D_8004B2F0[];
extern Mat D_8004B360;
extern Pal D_80050840[];
extern u8 D_8005836C[];
extern Col D_80058370;
extern s32 D_80058374;
extern Anim *D_8005837C;
void gfx_load_object_transform(Mat *);
void gfx_load_lights_for_object(void *, Mat *);
s32 math_mul_fixed(s32, s32);
void gfx_set_ambient_light(void *);
void gfx_get_ambient_light(void *);
void gfx_attach_loaded_node(Node *, s32);
void gfx_register_loaded_node(Node *);
void trk_add_scenery_object(Prim *);
void gfx_fade_palette_to_grey(u16, s32);
void gfx_set_palette_see_through(u16, s32);
void gfx_light_scenery_model(Spr *, s32);
void trk_clear_scenery_list(void);
void sys_register_cleanup(void (*)(void), s32);
Light *gfx_get_light_by_index(s32);
s32 gfx_count_lights(void);
s32 gfx_get_direct_light_level(void);
s32 gfx_get_ambient_level(void);
#define getTPage(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))
static __inline__ s32 PX(s32 v) { return (v << 6) & 0x7C0; }
static __inline__ s32 PY(s32 v) { return ((v << 4) & 0x100) | ((v >> 2) & 0x200); }
static __inline__ void Inc(s32 *q, s32 b) { *q += b; }
static __inline__ s32 PXu16(u16 v) { return (v << 6) & 0x7C0; }
static __inline__ s32 PYu16(u16 v) { return ((v << 4) & 0x100) | ((v >> 2) & 0x200); }
static __inline__ void XYu16(u16 v, s32 *x, s32 *y) { *x = (v << 6) & 0x7C0; *y = ((v << 4) & 0x100) | ((v >> 2) & 0x200); }
static __inline__ s32 PXu32(u32 v) { return (v << 6) & 0x7C0; }
static __inline__ s32 PYu32(u32 v) { return ((v << 4) & 0x100) | ((v >> 2) & 0x200); }
static __inline__ void XYu32(u32 v, s32 *x, s32 *y) { *x = (v << 6) & 0x7C0; *y = ((v << 4) & 0x100) | ((v >> 2) & 0x200); }
static __inline__ void Fix(s32 *p, s32 base) { s32 *q = p; if (*q == -1) *q = 0; else *q += base; }


static __inline__ s32 Null(void *p) { return p == 0; }

Node *gfx_prepare_model_file(Hdr *arg0, s32 arg1, s32 arg2) {
    Mat m;
    Hdr *h;
    Tex *tex;
    Node *node;
    Mesh *mesh;
    Spr *spr;
    Prim *prim;
    Anim *anim;
    s32 blobB, blobA, blobC;
    s32 i, j, n, k;
    s32 r, g, b;
    Col *c;

    if (arg0 == 0) return 0;
    r = 0;
    g = 0;
    b = 0;
    h = arg0;
    tex = (Tex *)(h + 1);
    D_80049E8C = h;
    node = (Node *)(tex + h->nTex);
    mesh = (Mesh *)(node + h->nNode);
    spr = (Spr *)(mesh + h->nMesh);
    prim = (Prim *)(spr + h->nSpr);
    anim = (Anim *)(prim + h->nPrim);
    blobB = (s32)(anim + h->nAnim);
    blobA = blobB + h->size10;
    blobC = blobA + h->size14;
    D_80049E8A = (gfx_get_ambient_level() * 0xFF) >> 16;
    D_80049E8B = (gfx_get_direct_light_level() * 0xFF) >> 16;
    gfx_get_ambient_light(D_8005836C);
    c = &D_80058370;
    n = gfx_count_lights();

    if (c) {
        if (n == 0) {
            c->r = c->g = c->b = 0;
        } else {
            for (k = 0; k < n; k++) {
                Light *l = gfx_get_light_by_index(k);
                r += l->r;
                g += l->g;
                b += l->b;
            }
            r /= n;
            g /= n;
            b /= n;
            c->r = (u32)r >> 9;
            c->g = (u32)g >> 9;
            c->b = (u32)b >> 9;
        }
    }
    gfx_set_ambient_light(D_80049A58);
    if (D_80049E7C == 0) {
        sys_register_cleanup(trk_clear_scenery_list, 0);
        D_80049E7C = 1;
    }
    m = D_8004B360;
    m.m[1][1] = -m.m[1][1];
    gfx_load_lights_for_object(D_8004B2F0, &D_8004B360);
    gfx_load_object_transform(&D_8004B360);
    for (i = 0; i < h->nTex; i++) {
        u16 v; u8 found; s32 tp, abr, x, y; u32 w; v = tex[i].tpage; w = tex[i].tpage; tp = (v >> 7) & 3; x = (w << 6) & 0x7C0; y = ((w << 4) & 0x100) | ((w >> 2) & 0x200); abr = (v >> 5) & 3;
        tex[i].tpage = getTPage(tp, abr, x, y) & 0xF9FF;
        if (tp == 2 && x < 320 && y == 0 && D_80049A5C < 2) {
            D_80050840[D_80049A5C].tpage = getTPage(2, abr, x, 256);
            D_80050840[D_80049A5C].old = tex[i].tpage;
            D_80050840[D_80049A5C].tex = &tex[i];
            D_80049A5C++;
        }
        found = 0;
        for (j = 0; j < i; j++) {
            if (tex[j].id == tex[i].id) {
                found = 1;
                break;
            }
        }
        if (!found) {
            if (D_80049E80 < 0xFF) gfx_fade_palette_to_grey(tex[i].id, D_80049E80);
            if (arg2 & 4) gfx_set_palette_see_through(tex[i].id, arg2);
        }
    }
    for (i = 0; i < h->nMesh; i++) {
        { s32 jj;
        for (jj = 0; jj < 3; jj++) {
            Fix(&mesh[i].lod[jj].a, blobA);
            Fix(&mesh[i].lod[jj].b, blobB);
        }
        }
        mesh[i].size = math_mul_fixed(mesh[i].size, 0x1C000);
        mesh[i].tex = tex;
    }
    for (i = 0; i < h->nSpr; i++) {
        spr[i].tex = tex;
        spr[i].size = math_mul_fixed(spr[i].size, 0x1C000);
        { s32 jj;
        for (jj = 0; jj < 1; jj++) {
            Fix(&spr[i].lod[jj].a, blobA);
            Fix(&spr[i].lod[jj].b, blobB);
        }
        }
        if (spr[i].lod[0].on) { Fix(&spr[i].f8, blobC); }
        gfx_light_scenery_model(&spr[i], arg2);
    }
    for (i = 0; i < h->nNode; i++) {
        Fix(&node[i].f4, (s32)node);
        Fix(&node[i].f8, (s32)node);
        Fix(&node[i].fC, (s32)node);
        Fix(&node[i].fA8, (s32)node);
        Fix(&node[i].f10, (s32)mesh);
        gfx_register_loaded_node(&node[i]);
        if (node[i].fC == 0) gfx_attach_loaded_node(&node[i], arg1);
    }
    for (i = 0; i < h->nPrim; i++) {
        u32 col;
        u8 a;
        CatPrim(&prim[i], 0);
        Fix(&prim[i].f10, (s32)spr);
        trk_add_scenery_object(&prim[i]);
        col = prim[i].col;
        a = (s32)((col >> 24) & 0xF0) * D_80049E8B / 255;
        if (a + D_80049E8A >= 0x100) a = ~D_80049E8A;
        prim[i].col = (col & 0x0FFFFFFF) | ((a & 0xF0) << 24);
    }
    for (i = 0; i < h->nAnim; i++) {
        Fix(&anim[i].spr, (s32)spr);
        anim[i].fC = 0;
        anim[i].f10 = 0;
    }
    if (h->nAnim) {
        D_8005837C = anim;
        D_80058374 = blobA;
        D_80049E98 = h->nAnim;
        for (i = 0; i < h->nAnim; i++) {
            Spr *s = (Spr *)anim[i].spr;
            if (s) {
                List *q = (List *)&s->p10;
Quad *qq = q->q; for (j = 0; j < q->n; j++, qq++) qq->fA = (qq->fA & 0xF800) | i;
            }
        }
    }
    gfx_set_ambient_light(D_8005836C);
    return h->nNode ? node : 0;
}
