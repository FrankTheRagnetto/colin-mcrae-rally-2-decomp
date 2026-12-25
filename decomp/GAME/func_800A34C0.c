/* gfx_create_car_lamps - Creates the glowing lamps of one car, notes its exhaust pipes, and ties each lamp to the nearest point of the bodywork so it moves with dents. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, y, z, w, a, b, c, d; } Pt;
typedef struct { V pos; V rot; s32 x18, x1C; u8 kind, x21; s8 x22, x23; s16 x24, x26; } Obj;
typedef struct { u8 pad0[0x6DC]; s32 x6DC; u8 pad6E0[0x3DA]; s8 xABA; } Car;
typedef struct { u8 pad0[0x78]; Pt *pt[1]; u8 pad7C[0x3A4]; s32 n[15]; s32 count; } Mesh;
extern void *D_800DE86C[][20];
extern s32 *D_800DEA4C[];
extern s32 D_800DEA64[];
extern Obj *D_800DEA7C[];
extern u8 D_800DEA94[];
extern s32 D_800DEA9C[];
extern s32 D_800DEAAC[];
s32 math_dot_product(V *, V *);
void sys_fill_memory(void *, s32, s32);
u8 race_has_rival_cars(void);
void *gfx_create_glow(s32, Obj *, V *, V *, s32, s32, s32, s32, s32, s32, s32, V *, s32);
void gfx_switch_glow(void *, s8);
s32 car_get_loose_panel_node(Car *, s32);
s32 *car_get_data_section(Car *, s32);
Mesh *car_get_damage_record(s32);
u8 car_is_damage_enabled(Car *);
void gfx_set_exhaust_position(Obj *, s32, s32);
void gfx_set_exhaust_glow(void *, s32, s32);

void gfx_create_car_lamps(Car *arg0) {
    s32 best[20];
    V d;
    V unused;
    V p;
    V zero;
    s32 i, j, k, n, many, col, a, t;
    s32 *list;
    Obj *o;
    Mesh *m;

    sys_fill_memory(&zero, 0, sizeof(V));
    list = car_get_data_section(arg0, 0);
    n = 0;
    D_800DEA4C[arg0->xABA] = list;
    D_800DEA7C[arg0->xABA] = (Obj *)(list + 1);
    many = 0;
    for (i = 0; i < *D_800DEA4C[arg0->xABA]; i++) {
        o = &D_800DEA7C[arg0->xABA][i];
        if (!car_is_damage_enabled(arg0) || o->x22 == -1) { col = arg0->x6DC; } else { col = car_get_loose_panel_node(arg0, o->x22); if (col == 0) col = arg0->x6DC; }
        a = 0;
        if (o->kind == 9) {
            a = 255;
        }
        d.x = 0;
        d.y = 0;
        d.z = 0;
        t = 0x10000;
        D_800DE86C[arg0->xABA][i] = gfx_create_glow(2, o, &o->rot, &zero, o->x18, o->x18, D_800DEA9C[o->x21], D_800DEAAC[o->x21], o->x1C, col, a, &d, t);
        if (race_has_rival_cars()) {
            gfx_switch_glow(D_800DE86C[arg0->xABA][i], 0);
        } else {
            gfx_switch_glow(D_800DE86C[arg0->xABA][i], 1);
        }
        best[i] = 0x3E80000;
        if (o->kind == 9) {
            gfx_set_exhaust_position(o, n, arg0->xABA);
            gfx_set_exhaust_glow(D_800DE86C[arg0->xABA][i], n, arg0->xABA);
            n++;
                } else if (o->kind == 6 || o->kind == 7) {
            many++;
        }
    }
    if (many > 0) {
        D_800DEA94[arg0->xABA] = 0;
    } else {
        D_800DEA94[arg0->xABA] = 1;
    }
    if (car_is_damage_enabled(arg0)) {
        m = car_get_damage_record(arg0->xABA);
        for (i = 0; i < m->count; i++) {
            for (j = 0; j < m->n[i]; j++) {
                for (k = 0; k < *D_800DEA4C[arg0->xABA]; k++) {
                    o = &D_800DEA7C[arg0->xABA][k];
                    p.x = m->pt[i][j].x << 11;
                    p.y = m->pt[i][j].y << 11;
                    p.z = m->pt[i][j].z << 11;
                    d.x = o->pos.x - p.x;
                    d.y = o->pos.y - p.y;
                    d.z = o->pos.z - p.z;
                    t = math_dot_product(&d, &d);
                    if (t < best[k]) {
                        best[k] = t;
                        o->x24 = i;
                        o->x26 = j;
                    }
                }
            }
        }
    }
    for (i = 5; i >= 0; i--) {
        D_800DEA64[i] = 0;
    }
}
