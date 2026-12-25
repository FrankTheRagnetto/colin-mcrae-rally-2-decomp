/* trk_prepare_knockable_models - Prepares the moving copies used when roadside objects are knocked down: four movable parts, up to five kinds of model, and whether each kind is thin enough to fly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 p[0xB4]; s8 fB4; } Obj;
typedef struct { s32 f0; Obj *obj; u8 p[0x50]; } Wheel;
typedef struct { u8 p[0x10]; s32 f10; } Item;
typedef struct { Item *item; s32 f4; } Entry;
typedef struct { s16 x, y, z; u8 p[6]; } Vtx;
typedef struct { u8 p[8]; u32 w; } Tri;
typedef struct { u16 first, n; Tri *tri; Vtx *vtx; } Part;
typedef struct { u8 p[0x18]; Part part; } Model;
extern u8 *D_800D732C;
extern Model **D_800D7330;
extern s32 *D_800D7334;
extern u8 D_800E19D8;
extern Wheel D_800E1A3C[4];
void *sys_alloc_memory(s32);
Obj *gfx_create_scene_node(s32);
s32 gfx_get_scene_root(void);
s32 trk_get_all_knockable_objects(Entry **);
u8 trk_is_same_object_look(Model *, s32);
Model *trk_build_knockable_model(s32);
void trk_get_knockable_model_size(void);
s32 math_div_fixed(s32, s32);
void trk_free_knockable_models(void);
void sys_register_cleanup(void (*)(void), s32);

void trk_prepare_knockable_models(void) {
    s32 idx[3];
    Vec max;
    Vec p;
    Entry *list;
    s32 i, j, k, n, best;
    s32 lim;

    for (i = 0; i < 4; i++) {
        D_800E1A3C[i].obj = gfx_create_scene_node(gfx_get_scene_root());
        D_800E1A3C[i].obj->fB4 = 3;
    }
    n = trk_get_all_knockable_objects(&list);
    lim = 5;
    D_800D7330 = sys_alloc_memory(lim * 4);
    for (i = 0; i < lim; i++) {
        D_800D7330[i] = 0;
    }
    D_800D732C = 0;
    if (n > 0) {
        D_800D732C = sys_alloc_memory(n);
        D_800E19D8 = 0;
        for (i = 0; i < n; i++) {
            s32 id;
            best = -1;
            id = list[i].item->f10;
            for (j = 0; j < D_800E19D8; j++) {
                if (trk_is_same_object_look(D_800D7330[j], id)) {
                    best = j;
                    j = D_800E19D8;
                }
            }
            if (best < 0 && D_800E19D8 < lim) {
                D_800D732C[i] = D_800E19D8;
                if ((D_800D7330[D_800E19D8] = trk_build_knockable_model(id)) == 0) {
                    D_800D732C[i] = 0;
                } else {
                    D_800E19D8++;
                }
                trk_get_knockable_model_size();
            } else {
                D_800D732C[i] = best;
            }
        }
    }
    D_800D7334 = 0;
    if (D_800E19D8 != 0) {
        D_800D7334 = sys_alloc_memory(D_800E19D8 * 4);
    }
    for (i = 0; i < D_800E19D8; i++) {
        Part *q;
        Tri *t;
        max.x = 0;
        max.y = 0;
        max.z = 0;
        q = &D_800D7330[i]->part;
        t = q->tri;
        t += q->first;
        for (j = 0; j < q->n; j++) {
            idx[0] = (t[j].w & 0x3FF) / 3;
            idx[1] = ((t[j].w >> 10) & 0x3FF) / 3;
            idx[2] = ((t[j].w >> 20) & 0x3FF) / 3;
            for (k = 0; k < 3; k++) {
                p.x = __builtin_abs(q->vtx[idx[k]].x << 11);
                p.y = __builtin_abs(q->vtx[idx[k]].y << 11);
                p.z = __builtin_abs(q->vtx[idx[k]].z << 11);
                if (max.x < p.x) max.x = p.x;
                if (max.y < p.y) max.y = p.y;
                if (max.z < p.z) max.z = p.z;
            }
        }
        if (math_div_fixed(max.z, max.x) < 0x4CCC) {
            D_800D7334[i] = 0;
        } else {
            D_800D7334[i] = 1;
        }
    }
    sys_register_cleanup(trk_free_knockable_models, 0);
}
