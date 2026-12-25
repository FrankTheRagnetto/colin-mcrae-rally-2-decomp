/* car_attach_models - Connects a car to its 3D models, body and four wheels, prepares its breakable parts and makes sure they are in the scene that gets drawn. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p[0xC]; s32 fC; u8 q[0xAA]; u16 fBA; } O;
typedef struct { s32 f0; O *f4; O *f8; } M;
typedef struct { u8 p[0x6D8]; O *a; O *b; O *w[4]; } C;
M *car_get_model_info(void);
O *gfx_find_node_by_part(O *, s32);
u8 race_get_game_mode(void);
u8 race_is_time_trial(void);
u8 race_is_ghost_enabled(void);
void car_setup_model_parts(s32, C *, s32);
s32 gfx_get_scene_root(void);
void gfx_move_node_to_parent(O *, s32);

static inline void set(C *c, M *m) { c->a = m->f8; c->b = m->f4; }
static inline void init(C *c, O *o, O *b) { c->a = o; c->b = b; c->w[0] = gfx_find_node_by_part(o, 1); c->w[1] = gfx_find_node_by_part(o, 2); c->w[2] = gfx_find_node_by_part(o, 3); c->w[3] = gfx_find_node_by_part(o, 4); }
void car_attach_models(s32 n, C *c) {
    M *m = car_get_model_info();
    O *o; O *b;

    o = m->f8; b = m->f4; c->a = o; c->b = b;
    c->w[0] = gfx_find_node_by_part(o, 1);
    c->w[1] = gfx_find_node_by_part(o, 2);
    c->w[2] = gfx_find_node_by_part(o, 3);
    c->w[3] = gfx_find_node_by_part(o, 4);
done:
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || (race_is_time_trial() && race_is_ghost_enabled() && n == 1)) {
        car_setup_model_parts(n, c, 0);
    } else {
        car_setup_model_parts(n, c, 1);
    }
    if (o->fC != gfx_get_scene_root()) {
        gfx_move_node_to_parent(o, gfx_get_scene_root());
    }
    if (c->b->fC != gfx_get_scene_root()) {
        gfx_move_node_to_parent(c->b, gfx_get_scene_root());
    }
    c->b->fBA &= ~2;
}

