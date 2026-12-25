/* gfx_select_particle_kinds - Tells the particle system to use the race's table of 32 kinds of particles, then hands back one of two addresses depending on the type of race; what those are used for was not seen. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
extern u8 D_800E42FC[];
extern u8 D_800FDA94[];
s32 car_get_random_pick_model(s32);
void gfx_set_particle_kinds(s32, void *);
s32 race_is_championship_finale(void);
s32 race_is_arcade(void);
s32 race_is_super_special_stage(void);

void *gfx_select_particle_kinds(void) {
    void *p = D_800FDA94;

    gfx_set_particle_kinds(0x20, D_800E42FC);
    if (race_is_championship_finale() == 0 && race_is_arcade() == 0 && race_is_super_special_stage() == 0) {
        p = car_get_random_pick_model;
    }
    return p;
}
