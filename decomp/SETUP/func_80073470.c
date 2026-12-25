/* menu_draw_stage_map_panel - Draws the whole stage panel of the service area: map, zoomed stage, markers, weather key, stage details, temperature and frame. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u16 a, b; s16 w, h; } Mode;
typedef struct { s16 x, y, w, h; } R;
typedef struct { s32 id; R r; } Q;
typedef struct { u8 p[0x4C]; u8 k; u8 q[3]; } T;
extern Mode *D_80049A00;
extern u8 D_80077D5C[];
extern s8 D_8007C91C;
extern Q D_8007C928;
extern T D_8007C95C[];
u8 track_get_rally(void);
void menu_draw_overview_map(void);
void menu_draw_zoomed_stage_map(s32);
void menu_draw_map_stage_markers(void);
void menu_draw_weather_legend(void);
void menu_draw_rally_notes(s32);
void menu_draw_stage_details(s32, s32);
void menu_draw_stage_temperature(s32);
void menu_draw_map_box_outline(R *, u8 *, s32);
void menu_draw_stage_map_panel(void) {
    R r;
    T *t;
    menu_draw_overview_map();
    menu_draw_zoomed_stage_map(D_8007C91C);
    menu_draw_map_stage_markers();
    menu_draw_weather_legend();
    if (D_8007C91C != -1) {
        t = &D_8007C95C[D_8007C91C];
        menu_draw_rally_notes(track_get_rally());
        menu_draw_stage_details(track_get_rally(), t->k);
        menu_draw_stage_temperature(t->k);
    }
    r = D_8007C928.r;
    r.x = r.x * D_80049A00->w / 640;
    r.y = r.y * D_80049A00->h / 480 - 10;
    r.w = r.w * D_80049A00->w / 640;
    r.h = r.h * D_80049A00->h / 480;
    menu_draw_map_box_outline(&r, D_80077D5C, 0);
}
