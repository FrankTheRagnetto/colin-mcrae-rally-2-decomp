/* text_load_race_fonts - Loads the nine letter styles used in the race, sends their pictures to video memory and keeps only the letter tables. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80054B6C[];
extern u8 D_8005B10C[];
extern s32 D_800D6CA8;
void *loading_get_fonts_folder(void);
void text_register_font(s32, s32, s32);
s32 text_init_fonts(u8);
s32 gfx_load_picture(s32, s32);
s32 cd_take_next_pack_item(void);
s32 cd_open_pack(u8 *);
void text_free_race_fonts(void);

void text_load_race_fonts(void) {
    s32 a[9];
    s32 b[9];
    s32 c[9];
    s32 i, end;

    text_init_fonts(9);
    sys_register_cleanup(text_free_race_fonts, 0);
    sprintf(D_80054B6C, D_8005B10C, loading_get_fonts_folder());
    D_800D6CA8 = cd_open_pack(D_80054B6C);
    for (i = 0; i < 9; i++) {
        a[i] = cd_take_next_pack_item();
    }
    for (i = 0; i < 9; i++) {
        b[i] = cd_take_next_pack_item();
    }
    end = b[0];
    for (i = 0; i < 9; i++) {
        c[i] = gfx_load_picture(b[i], 0);
    }
    for (i = 0; i < 9; i++) {
        text_register_font(a[i], c[i], i);
    }
    sys_resize_memory(D_800D6CA8, end - D_800D6CA8);
}
