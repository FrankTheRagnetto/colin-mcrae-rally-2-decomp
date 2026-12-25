/* save_write_file_window - Runs the memory card window for saving one file (the settings or a player profile): picks the card, asks before overwriting, writes it, and tells whether it was saved. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80090AAC;
extern u32 D_80090AB4;
extern s32 D_80090AB8;
extern s32 D_80090ABC;
extern s32 D_80090AC0;
extern s32 D_80090AC4;
extern s32 D_80090AC8;
extern s32 D_80090ACC;
extern u8 D_80090AD0;
extern s8 D_80090AD1;
extern s8 D_80090AD2;
extern s8 D_80090AD3;
extern s8 D_80090AF4;
extern s32 D_80090D00;
extern s8 D_80090D30;
extern s8 D_80090D31;
extern s8 D_80090D40;
extern s8 D_80090D41;
extern s32 D_80090D50;

u8 save_write_file_window(s32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 temp_s0;
    s32 temp_s1;

    D_80090ABC = arg0;
    D_80090AB4 = arg1;
    D_80090AC4 = arg2;
    D_80090AC8 = arg3;
    D_80090AD0 = 0;
    D_80090AF4 = 0;
    D_80090D30 = 0;
    D_80090D31 = 0;
    D_80090D00 = 0;
    D_80090D40 = 0;
    D_80090D41 = 0;
    D_80090AB8 = arg6;
    D_80090AC0 = arg5;
    D_80090ACC = arg4;
    D_80090AD3 = (s8) arg7;
    D_80090D50 = text_get_string(0xFB);
    D_80090AAC = 0xC;
    if ((u32) D_80090AB4 < 2U) {
        D_80090AD1 = save_probe_card(D_80090AB4) != 1;
        D_80090AD2 = 0;
    } else {
        D_80090AD2 = 1;
    }
    gfx_redisplay_last_frame();
    gfx_redisplay_last_frame();
    temp_s1 = gfx_enable_background_fill(0);
    func_80028448(0);
    gfx_present_frame();
    func_8002A944(0);
    do {
        pad_update_all();
        temp_s0 = save_update_card_dialog();
        save_draw_card_dialog();
        func_8002A944(0);
        gfx_present_frame();
        snd_update_voices();
        save_draw_card_dialog();
        func_8002A944(0);
        gfx_present_frame();
    } while (!(temp_s0 & 0xFF));
    gfx_enable_background_fill(temp_s1 & 0xFF);
    sys_skip_next_drawing();
    return D_80090AD0;
}
