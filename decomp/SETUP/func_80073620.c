/* menu_update_stage_map - Makes the map follow the stage picked in the menu and moves its zoom on; while the zoom is running the menu does not take changes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p[0x20]; s32 f20; u8 q[0x29]; u8 f4D; u8 r[2]; } E;
extern s32 D_8007C818;
extern s32 D_8007C868;
extern s8 D_8007C91C;
extern s32 D_8007C920;
extern E D_8007C95C[];
s32 sys_get_clock_hundredths(void);
void *menu_service_get_main();
void menu_map_select_stage(s32);
void menu_set_allowed_controls(void *, s32, s32, s32, s32);
void menu_update_map_zoom(void);

static inline s32 busy(s8 i) { return D_8007C95C[i].f4D; }
static inline s32 busy2(E *e) { return e->f4D; }
static inline u8 bz(s32 i) { return D_8007C95C[i].f4D; }
static inline u8 bz2(void) { return D_8007C95C[D_8007C91C].f4D; }
static inline u8 chk(void) {
    u8 b = 0;
    if (D_8007C91C == -1 || (D_8007C95C[D_8007C91C].f4D == 0 && D_8007C95C[D_8007C91C].f20 == 0)) b = 1;
    return b;
}
#define T chk()
static inline void start(s32 n) {
    n %= D_8007C868;
    if (T) {
        D_8007C91C = n;
        D_8007C818 = sys_get_clock_hundredths();
        D_8007C920 = 0;
    }
}
static inline void sel(s32 n) { if (D_8007C91C != n) start(n); }
void menu_update_stage_map(s32 n) {
    E *e; s32 k; u8 b;
    e = &D_8007C95C[D_8007C91C]; if (e->f4D == 0) {
        if (D_8007C91C != n) {
            n %= D_8007C868;
            menu_map_select_stage(n);
        }
        menu_set_allowed_controls(menu_service_get_main(), 1, 1, 1, 1);
        if (D_8007C91C != n) {
            n %= D_8007C868;
            if (T) {
                D_8007C91C = n;
                D_8007C818 = sys_get_clock_hundredths();
                D_8007C920 = 0;
            }
        }
    } else {
        menu_set_allowed_controls(menu_service_get_main(D_8007C91C), 0, 0, 0, 0);
    }
    menu_update_map_zoom();
}

