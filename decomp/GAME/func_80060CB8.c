/* car_clean_off_mud - Makes a dirty car clean again: reloads its paintwork from disc and resets the mud counters. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct { u8 p[8]; RC rect; u16 speed, lim, acc, n; u8 done, on, pad[2]; } E;
typedef struct { u8 p[0x1A]; s16 a, b, c; } DR;
extern u8 D_80054B6C[];
extern RC D_8005AE40;
extern u8 D_8005AE68[];
extern s32 D_800D6B28;
extern s32 D_800D6B2C;
extern s32 D_800D6B30[];
extern u8 D_800D6B40;
extern DR D_800D8F88;
extern E D_800D8FB8[];
s32 car_get_base_model(s32);
s32 race_get_player_car(s32);
void gfx_free_polygon_buffers(void);
void gfx_restore_polygon_buffers(void);
void sprintf(u8 *, u8 *, s32, s32, s32);
void sys_free_memory(s32);
void func_80028448(s32);
void LoadImage(RC *, DR *);
void StoreImage(RC *, DR *);
void gfx_load_picture(s32 *, s32);
s32 *cd_take_next_pack_item(void);
s32 cd_open_pack(u8 *);
s32 race_get_current_turn(void);
s32 car_build_file_path(s32);

static inline void draw(RC *r) {
    if (r != NULL) {
        RC v = D_8005AE40;

        StoreImage(r, &D_800D8F88);
        func_80028448(0);
        D_800D8F88.a = 0x216D;
        D_800D8F88.b = 0x10C8;
        D_800D8F88.c = 0x885;
        v.x = r->x;
        v.y = r->y;
        LoadImage(&v, &D_800D8F88);
        func_80028448(0);
    }
}

static inline void reset(void) {
    s32 i;

    D_800D6B28 = 0;
    for (i = 0; i < D_800D6B2C; i++) {
        D_800D8FB8[i].acc = 0;
        D_800D8FB8[i].n = 0;
        D_800D8FB8[i].done = 0;
    }
    for (i = 0; i < 4; i++) {
        D_800D6B30[i] = 0;
    }
    D_800D6B40 = 0;
}

void car_clean_off_mud(void) {
    s32 i;
    s32 t;

    if (D_800D6B2C > 0 && D_800D6B40) {
        gfx_free_polygon_buffers();
        t = race_get_player_car(race_get_current_turn());
        car_get_base_model(t);
        sprintf(D_80054B6C, D_8005AE68, car_build_file_path(t), 0x43, 1);
        t = cd_open_pack(D_80054B6C);
        if (t != 0) {
            for (i = 0; i < 5; i++) {
                cd_take_next_pack_item();
            }
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
            sys_free_memory(t);
        }
        gfx_restore_polygon_buffers();
        for (i = 0; i < D_800D6B2C; i++) {
            if (D_800D8FB8[i].on) {
                draw(&D_800D8FB8[i].rect);
            }
        }
        reset();
    }
}
