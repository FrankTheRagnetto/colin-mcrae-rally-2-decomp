/* gfx_light_scenery_model - Bakes the stage's brightness into the colours of a scenery model when it is loaded, or paints it all one grey if asked. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef short s16; typedef unsigned int u32;
typedef struct { u8 r, g, b, pad3; u8 pad4[6]; u16 lum; u8 padC[4]; } Vtx;
typedef struct { u16 n; u8 flags; u8 pad3; Vtx *v; s32 unk8; } Group;
typedef struct { u8 pad0[0x10]; Group g[1]; } Model;
extern u8 D_80049E88;
extern u8 D_80049E89;
extern u8 D_80049E8A;
extern u8 D_80049E8B;

void gfx_light_scenery_model(Model *m, s32 arg1) {
    s32 i;
    s32 j;
    Vtx *v;
    Group *g;

    if (m != 0) {
        for (i = 0; i < 1; i++) {
            g = &m->g[i];
            v = g->v;
            g->flags &= ~4;
            if (!(g->flags & 0x40)) {
                if (arg1 & 8) {
                    g->flags |= 0x80;
                } else if (arg1 & 0x10) {
                    g->flags &= ~0x80;
                }
                for (j = 0; j < g->n; v++, j++) {
                    if (g->flags & 2) {
                        v->r = 0x80;
                        v->g = 0x80;
                        v->b = 0x80;
                        g->flags &= ~0x80;
                    } else {
{ u8 a = ~((v->r + v->g + v->b) / 3); v->lum = (v->lum & 0x7FF) | ((a << 8) & 0xF800);
 }
                        if (D_80049E88 != 0) {
                            v->r = D_80049E89 * D_80049E8B / 255;
                            v->g = D_80049E89 * D_80049E8B / 255;
                            v->b = D_80049E89 * D_80049E8B / 255;
                        } else {
                            v->r = v->r * D_80049E8B / 255;
                            v->g = v->g * D_80049E8B / 255;
                            v->b = v->b * D_80049E8B / 255;
                        }
                        if (v->r + D_80049E8A > 255) {
                            v->r = 255 - D_80049E8A;
                        }
                        if (v->g + D_80049E8A > 255) {
                            v->g = 255 - D_80049E8A;
                        }
                        if (v->b + D_80049E8A > 255) {
                            v->b = 255 - D_80049E8A;
                        }
                    }
                }
            }
        }
    }
}
