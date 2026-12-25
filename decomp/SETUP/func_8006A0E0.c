/* menu_draw_stage_forecast_page - Draws a plain page with the rally name, the numbers of the coming stages and the weather forecast of the chosen one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[4]; s16 w, h; } Scr;
typedef struct { u8 pad[0x10]; s32 x; u8 y[7]; u8 b; u8 z[8]; } Dummy;
typedef struct { u8 a[3]; u8 b; u8 c[0x10]; } Item;
typedef struct { u8 pad[0x18]; Item e[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B524[];
extern u8 D_8005B550[];
extern u8 D_8005B558[];
extern u8 D_8005B55C[];
extern u8 D_80075D98[];
extern u8 D_80075D9C[];
s32 *track_get_stage_weather(s32);
s32 track_get_rally(void);
s32 track_get_stage(void);
u8 *text_get_string(s32);
s32 menu_find_line_index(void *, s32);
s32 race_count_stages_until_service(void);
Menu *menu_service_get_main(void);
void menu_update_stage_map(s32);
void menu_draw_stage_map_panel(void);
void text_draw_string(s32, u8 *, s16, s16, void *, s32);
void sprintf();

void menu_draw_stage_forecast_page(void) {
    s32 i;

    text_draw_string(0, text_get_string(0x98), D_80049A00->w * 0x25F / 640, D_80049A00->h * 0x64 / 480 - 0xA, D_80075D98, 0xC);
    sprintf(D_80054B6C, D_8005B524, text_get_string((u8)track_get_rally() + 0x8F));
    text_draw_string(0, D_80054B6C, D_80049A00->w * 0x25F / 640, D_80049A00->h / 4 - 0xA, D_80075D98, 0xC);
    sprintf(D_80054B6C, D_8005B550);
    text_draw_string(0, D_80054B6C, D_80049A00->w * 0x25F / 640, D_80049A00->h / 3 - 0xA, D_80075D98, 0xC);
    for (i = 0; i < race_count_stages_until_service(); i++) {
        s32 n;
        sprintf(D_80054B6C, D_8005B558, (u8)track_get_stage() + (n = i + 1));
        if (i == menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 0)].b) {
            text_draw_string(0, D_80054B6C, D_80049A00->w * 0x25F / 640, D_80049A00->h * 0xB4 / 480 + D_80049A00->h * 0x14 / 480 * i - 0xA, D_80075D98, 0xC);
        } else {
            text_draw_string(0, D_80054B6C, D_80049A00->w * 0x25F / 640, D_80049A00->h * 0xB4 / 480 + D_80049A00->h * 0x14 / 480 * i - 0xA, D_80075D9C, 0xC);
        }
    }
    sprintf(D_80054B6C, D_8005B55C, text_get_string(*track_get_stage_weather(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 0)].b) + 0x99));
    text_draw_string(0, D_80054B6C, D_80049A00->w * 0x64 / 640, D_80049A00->h * 0x190 / 480 - 0xA, D_80075D9C, 9);
    menu_update_stage_map(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 0)].b);
    menu_draw_stage_map_panel();
}
