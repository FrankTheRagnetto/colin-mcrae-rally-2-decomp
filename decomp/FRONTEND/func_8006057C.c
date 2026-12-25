/* save_confirm_and_save_profile - Asks whether to save a player's profile, showing its name and date, then updates it on the memory card; tells whether it worked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 a; u32 f4; u8 b8, b9, bA; } P;
extern u8 D_8005AF90[];
extern s32 D_80090AAC, D_80090AB8, D_80090ABC, D_80090AC0, D_80090AC4, D_80090AC8, D_80090ACC;
extern u32 D_80090AB4;
extern u8 D_80090AD0;
extern s8 D_80090AD1, D_80090AD2, D_80090AD3, D_80090AF4;
extern s32 D_80090D00;
extern u8 D_80090D04[];
extern s32 D_80090D24, D_80090D28, D_80090D2C;
extern s8 D_80090D30, D_80090D31;
extern s32 D_80090D34, D_80090D38, D_80090D3C;
extern s8 D_80090D40, D_80090D41;
extern u8 *D_80090D50;
void gfx_present_frame(void);
void gfx_redisplay_last_frame(void);
u8 gfx_enable_background_fill(u8);
void sprintf(void *, void *, P *, s32, s32, s32);
void snd_update_voices(void);
void func_80028448(s32);
void func_8002A944(s32);
void pad_update_all(void);
u8 *text_get_string(s32);
void sys_skip_next_drawing(void);
s32 save_probe_card(s32);
void save_draw_card_dialog(void);
u8 save_update_card_dialog(void);

u8 save_confirm_and_save_profile(s32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, P *arg7) {
    u8 old;
    u8 done;

    D_80090ABC = arg0;
    D_80090AB4 = arg1;
    D_80090AC4 = arg2;
    D_80090AC8 = arg3;
    D_80090AD0 = 0;
    D_80090AD3 = 0;
    D_80090AF4 = 0;
    D_80090D30 = 1;
    D_80090D31 = 0;
    D_80090D00 = 0;
    D_80090D40 = 0;
    D_80090D41 = 0;
    D_80090AB8 = arg6;
    D_80090AC0 = arg5;
    D_80090ACC = arg4;
    D_80090D50 = text_get_string(0x10C);
    sprintf(D_80090D04, D_8005AF90, arg7, (arg7->f4 >> 16) & 0x1F, (arg7->f4 >> 8) & 0xF, (arg7->f4 & 0xFF) + 0x73A);
    D_80090D24 = arg7->b8;
    D_80090D28 = arg7->b9;
    D_80090D2C = arg7->bA;
    D_80090D34 = 0;
    D_80090D38 = 0;
    D_80090D3C = 0;
    D_80090AAC = 0x15;
    if (D_80090AB4 < 2) {
        D_80090AD1 = save_probe_card(D_80090AB4) != 1;
        D_80090AD2 = 0;
    } else {
        D_80090AD2 = 1;
    }
    gfx_redisplay_last_frame();
    gfx_redisplay_last_frame();
    old = gfx_enable_background_fill(0);
    func_80028448(0);
    gfx_present_frame();
    func_8002A944(0);
    do {
        pad_update_all();
        done = save_update_card_dialog();
        save_draw_card_dialog();
        func_8002A944(0);
        gfx_present_frame();
        snd_update_voices();
        save_draw_card_dialog();
        func_8002A944(0);
        gfx_present_frame();
    } while (!done);
    gfx_enable_background_fill(old);
    sys_skip_next_drawing();
    return D_80090AD0;
}
