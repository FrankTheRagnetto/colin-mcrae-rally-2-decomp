/* menu_open_difficulty - Opens the difficulty choice on the current level and lets expert be chosen only once it is unlocked, or with a secret name. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[7]; u8 unk7; u8 pad8[0x34]; u32 lo : 16; u32 b16 : 1; u32 hi : 15; } Obj;
u32 *save_get_unlock_progress(void);
u8 save_is_secret_name_active(s32);
s32 race_get_difficulty(void);

void menu_open_difficulty(Obj *arg0) {
    if ((*save_get_unlock_progress() & 1) || save_is_secret_name_active(0xD)) {
        arg0->b16 = 1;
    } else {
        arg0->b16 = 0;
    }
    arg0->unk7 = race_get_difficulty();
}
