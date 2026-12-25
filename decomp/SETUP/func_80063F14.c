/* car_rebuild_damage_for_setup - Makes the car in the set-up screens look as battered as it left the last stage: clean body first, then every remembered knock again, cracked glass, lost panels, sagging suspension and bent wheels. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[12]; s8 next; } N;
typedef struct { N n[20]; u8 count, first; u8 p[0x22]; u8 on[4]; } T;
typedef struct { u8 p[0x26B]; u8 b[0x11]; } R;
extern u8 D_80075D80[];
extern R D_8007A150[];
T *car_get_carried_state(s32);
void gfx_redisplay_last_frame(void);
u8 gfx_enable_background_fill(u8);
void car_restore_clean_body(s32);
void func_8002A944(s32);
void car_unpack_stored_knock(N *);
void car_apply_knock_to_shown_body(s32);
void car_load_bent_suspension(s32);
void car_load_bent_wheels(s32);
void car_show_broken_glass(s32);

void car_rebuild_damage_for_setup(s32 arg0) {
    R *r;
    T *t;
    N *n;
    s32 i;

    gfx_enable_background_fill(0);
    func_8002A944(0);
    gfx_redisplay_last_frame();
    r = &D_8007A150[arg0];
    car_restore_clean_body(arg0);
    t = car_get_carried_state(arg0);
    n = &t->n[t->first];
    if (t->count != 0) {
        while (n != NULL) {
            car_unpack_stored_knock(n);
            car_apply_knock_to_shown_body(arg0);
            if (n->next == -1) {
                n = NULL;
            } else {
                n = &t->n[n->next];
            }
        }
    }
    car_show_broken_glass(arg0);
    for (i = 0; i < 4; i++) {
        if (t->on[i] != 0) {
            r->b[D_80075D80[i]] = 0;
        }
    }
    car_load_bent_suspension(arg0);
    car_load_bent_wheels(arg0);
    gfx_enable_background_fill(1);
    func_8002A944(0);
    gfx_redisplay_last_frame();
}
