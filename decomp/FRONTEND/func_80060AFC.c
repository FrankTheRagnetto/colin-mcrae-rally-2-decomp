/* save_load_file_window - Runs the memory card window for loading one file (the settings or a player profile): shows the messages and questions, checks that the file is valid, and tells whether it was loaded. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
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

u8 save_update_card_dialog(void); s32 save_probe_card(s32); u8 gfx_enable_background_fill(u8); void gfx_redisplay_last_frame(void); void func_80028448(s32); void gfx_present_frame(void); void func_8002A944(s32); void pad_update_all(void); void save_draw_card_dialog(void); void snd_update_voices(void); void sys_skip_next_drawing(void);

u8 save_load_file_window(s32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 temp_s0;
    u8 temp_s1;

    D_80090AB4 = arg1;
    D_80090ABC = arg0;
    D_80090AC0 = 0;
    D_80090AC4 = arg2;
    D_80090AC8 = arg3;
    D_80090AD0 = 0;
    D_80090AD3 = 0;
    D_80090AF4 = 0;
    D_80090D30 = 0;
    D_80090D31 = 0;
    D_80090D40 = 0;
    D_80090D41 = 0;
    D_80090AAC = 5;
    D_80090AB8 = arg5;
    D_80090ACC = arg4;
    D_80090D00 = arg6;
    D_80090D50 = arg7;
    if (arg1 < 2U) {
        D_80090AD1 = save_probe_card(arg1) != 1;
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
    } while (!temp_s0);
    gfx_enable_background_fill(temp_s1);
    sys_skip_next_drawing();
    return D_80090AD0;
}
