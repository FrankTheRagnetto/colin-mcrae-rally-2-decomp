/* save_write_new_profile - Saves a driver profile to the memory card, after stamping it with check numbers and a title with name and birthday. It lets the player choose the card and remembers which one was used. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 day : 8; u32 month : 4; u32 p12 : 4; u32 h : 5; u32 p21 : 7; u32 slot : 2; u32 p30 : 2; } Date;
typedef struct { s32 n0, n4, f8, fC; s32 f10; Date d; u8 p18[0x62C]; s32 k644, k648; } Save;
extern u8 D_8005B06C[];
extern u8 D_8005B094[];
extern u8 D_8009A790[];
u8 save_write_file_window(u8 *, s32, Save *, s32, s32, u8 *, s32, s32);
s32 save_get_card_slot(void);
s32 menu_get_active_pad(void);
void save_encode_profile_filename(s32 *, u8 *);
void sprintf(u8 *, u8 *, s32 *, s32, s32, s32);
static inline u32 rnd(void) {
    s32 a = rand();
    s32 b = rand();
    return (a << 20) ^ (b << 10) ^ rand();
}
s32 save_write_new_profile(s32 arg0, Save *arg1) {
    u8 name[0x20];
    s32 c;
    u8 r;
    __builtin_memcpy(D_8009A790, D_8005B06C, 13);
    save_encode_profile_filename(&arg1->f10, D_8009A790 + 12);
    c = menu_get_active_pad();
    arg1->f8 = 0x3E692D05;
    arg1->fC = 0x64C;
    arg1->k644 = rnd() | 0xAA000000;
    arg1->k648 = rnd() | 0x69000000;
    arg1->n0 = ~arg1->k644;
    arg1->n4 = ~arg1->k648;
    sprintf(name, D_8005B094, &arg1->f10, arg1->d.h, arg1->d.month, arg1->d.day + 0x73A);
    r = save_write_file_window(D_8009A790, -1, arg1, 0, 0x64C, name, c, 1);
    if (r) arg1->d.slot = save_get_card_slot();
    return r;
}
