/* save_run_progress_screen - Opens the memory card window from the service area, keeps it on screen until the player has saved or given up, and tells whether the save worked. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_80074A58;
extern u32 D_80074A60;
extern s32 D_80074A64;
extern s32 D_80074A68;
extern s32 D_80074A6C;
extern s32 D_80074A70;
extern s32 D_80074A74;
extern s32 D_80074A78;
extern u8 D_80074A7C;
extern s8 D_80074A7D;
extern s8 D_80074A7E;
extern s8 D_80074A7F;
extern s8 D_80074AA0;
extern s32 D_80074CAC;
extern s8 D_80074CDC;
extern s8 D_80074CDD;
extern s8 D_80074CEC;
extern s8 D_80074CED;
extern s32 D_80074CF0;
extern s32 D_80074CF4;
extern s8 D_80074CF8;
extern s32 D_80074CFC;


u8 save_run_progress_screen(s32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 temp_s0;
    s32 temp_s1;

    D_80074A68 = arg0;
    D_80074A60 = arg1;
    D_80074A7C = 0;
    D_80074A7F = 0;
    D_80074AA0 = 1;
    D_80074CDC = 0;
    D_80074CDD = 0;
    D_80074CAC = 0;
    D_80074CEC = 0;
    D_80074CED = 1;
    D_80074CF0 = arg2;
    D_80074A74 = 0;
    D_80074A78 = 0x1E00;
    D_80074A64 = arg6;
    D_80074A6C = arg5;
    D_80074CF4 = arg4;
    D_80074A70 = sys_alloc_memory(0x1E00);
    D_80074CF8 = 1;
    D_80074CFC = text_get_string(0x12B);
    D_80074A58 = 5;
    if ((u32) D_80074A60 < 2U) {
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        D_80074A7E = 0;
    } else {
        D_80074A7E = 1;
    }
    gfx_redisplay_last_frame();
    gfx_redisplay_last_frame();
    temp_s1 = gfx_enable_background_fill(0);
    func_80028448(0);
    gfx_present_frame();
    func_8002A944(0);
    do {
        pad_update_all();
        temp_s0 = save_update_service_card_dialog();
        save_draw_service_card_dialog();
        func_8002A944(0);
        gfx_present_frame();
        snd_update_voices();
        save_draw_service_card_dialog();
        func_8002A944(0);
        gfx_present_frame();
    } while (!(temp_s0 & 0xFF));
    gfx_enable_background_fill(temp_s1 & 0xFF);
    sys_skip_next_drawing();
    return D_80074A7C;
}

