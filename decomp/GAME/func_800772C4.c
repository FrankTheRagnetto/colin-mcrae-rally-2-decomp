/* cam_place_on_car - Puts an on-car camera at its fixed spot on the car, using that car's own list of spots, with other spots when the screen is split one above the other. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; V t; } M;
typedef struct { u8 id; u8 pad[7]; M m; s32 x38, x3C, x40, x44, x48, x4C; } Cam;
extern u8 D_800DA680[];
extern u8 D_800DA684[];
extern s32 D_800DA690[];
extern V *D_800DA6A0[];
u8 gfx_is_split_stacked(void);
s32 race_get_view_count(void);
void math_get_matrix_position(V *, M *);
void func_8002E2A8(V *, M *);
void math_set_identity_transform(M *);
void math_combine_transforms(M *, M *, M *);
u8 race_is_shared_results_stage(void);
u8 gfx_is_split_screen(void);

static inline V *get(V *t, s32 k) { return &t[k]; }
void cam_place_on_car(Cam *arg0, M *arg1) {
    M m;
    V a, b, pos;
    V *tab = D_800DA6A0[D_800DA684[arg0->id]];
    V *p; s32 v; s32 k; u8 w;

    if (gfx_is_split_screen() && gfx_is_split_stacked() && !race_is_shared_results_stage()) {
        k = D_800DA680[arg0->id];
        if (k != 0) {
            w = k;
            if (k == 2) p = &tab[4]; else goto J;
        } else p = &tab[3];
    } else {
        w = D_800DA680[arg0->id];
J:      p = &tab[w];
    }
    pos = *p;
    if (race_get_view_count() >= 2 && !race_is_shared_results_stage() && D_800DA680[arg0->id] != 0) {
        pos.y += 0x4CCC;
    }
    math_set_identity_transform(&m);
    func_8002E2A8(&pos, &m);
    arg0->m.t.x = 0;
    arg0->m.t.y = 0;
    arg0->m.t.z = 0;
    math_combine_transforms(&arg0->m, &m, &arg0->m);
    math_get_matrix_position(&a, &arg0->m);
    math_get_matrix_position(&b, arg1);
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    func_8002E2A8(&a, &arg0->m);
v = D_800DA690[arg0->id]; arg0->x44 = 0xB333; arg0->x3C = 0x1999; arg0->x48 = 0; arg0->x4C = 0x10000; arg0->x40 = 0; arg0->x38 = v;
}
