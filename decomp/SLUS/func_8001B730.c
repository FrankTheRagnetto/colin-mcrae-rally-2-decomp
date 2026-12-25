/* gfx_draw_race_view_extras - Draws what is special to a race in one player's view: sky, weather, car aerials, the drawing order of the car pieces, mud on the car and the night lights. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p[0x2A4]; V pos; } C;
typedef struct { V pos; u8 p[0x48]; } E;
extern V D_8004C5E8;
extern s32 D_8004C5F4;
extern E D_800DACEC[];
extern C *D_800DE5D0[];
s32 math_vector_length(V *);
s32 sys_get_program(void);
void race_is_taking_turns(void);
s32 track_is_night(void);
s32 race_get_view_count(void);
s32 race_has_rival_cars(void);
void gfx_set_near_sorting_distance(s32);
void math_get_matrix_position(V *, E *);
void func_8005CC88(s32, s32);
void func_8005E490(s32, s32);
void func_8005EE34(s32, s32, s32);
void func_8005F438(s32, s32);
void func_80060EE4(s32);
void func_80073E78(s32, s32, s32);
u8 func_8007CDAC(u8);
s16 func_800A31F4(void);
s32 func_800A3204(void);
void func_800D3A98(s32, s32);
void func_800D4E04(s32);
u8 func_800D6660(void);
void func_800E575C(s32);

void gfx_draw_race_view_extras(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    C *c;
    s16 i;
    s32 t;

    if (sys_get_program() == 4) {
        if (race_get_view_count() >= 2) {
            race_is_taking_turns();
        }
        c = D_800DE5D0[func_8007CDAC(arg3)];
        if (track_is_night() == 0 || race_get_view_count() >= 2) {
            func_800D4E04(arg3);
        }
        if (!func_800D6660()) {
            func_8005CC88(arg1, arg2);
        }
        func_800D3A98(arg2 + 0x84, arg3);
        t = func_800A3204();
        func_80073E78(t, func_800A31F4(), arg3);
        math_get_matrix_position(&D_8004C5E8, &D_800DACEC[arg3]);
        D_8004C5E8.x -= c->pos.x;
        D_8004C5E8.y -= c->pos.y;
        D_8004C5E8.z -= c->pos.z;
        D_8004C5F4 = math_vector_length(&D_8004C5E8);
        D_8004C5F4 -= 0x10000;
        if (D_8004C5F4 < 0x10000) {
            D_8004C5F4 = 0x10000;
        }
        gfx_set_near_sorting_distance(D_8004C5F4 - 0x10000);
        if (race_has_rival_cars()) {
            for (i = 0; i < func_800A31F4(); i++) {
                func_8005EE34(i, arg1, arg3);
            }
        } else {
            func_8005F438(arg3, arg1);
        }
        if (!(arg3 & 1) && race_get_view_count() == 1) {
            func_80060EE4(0);
        }
        if (track_is_night()) {
            func_800E575C(0);
            func_8005E490(arg3, arg3);
        }
    }
}
