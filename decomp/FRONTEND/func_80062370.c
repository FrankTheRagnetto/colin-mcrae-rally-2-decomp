/* save_update_profile - Writes a driver profile again to the memory card it came from, for example after a race, with fresh check numbers. */
typedef unsigned char u8; typedef char s8; typedef int s32; typedef unsigned int u32;
typedef struct { s8 c[13]; } Name;
typedef struct { s32 p0; u32 year : 8; u32 month : 4; u32 p12 : 4; u32 day : 5; u32 p21 : 7; u32 slot : 2; u32 p30 : 2; } Body;
typedef struct { s32 n0, n1, magic, size; Body b; u8 pad[0x644 - 0x18]; s32 k0, k1; } Save;
extern Name D_8005B06C;
extern s8 D_8005B094[];
extern Name D_8009A790;
s32 rand(void);
s32 menu_get_active_pad(void);
void save_encode_profile_filename(Body *, s8 *);
void sprintf(s8 *, s8 *, Body *, s32, s32, s32);
s32 save_confirm_and_save_profile(Name *, s32, Save *, s32, s32, s8 *, s32, Body *);

u8 save_update_profile(s32 arg0, Save *arg1) {
    s8 buf[32];
    s32 id;

    D_8009A790 = D_8005B06C;
    save_encode_profile_filename(&arg1->b, &D_8009A790.c[12]);
    id = menu_get_active_pad();
    arg1->magic = 0x3E692D05;
    arg1->size = 0x64C;
    arg1->k0 = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0xAA000000;
    arg1->k1 = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0x69000000;
    arg1->n0 = ~arg1->k0;
    arg1->n1 = ~arg1->k1;
    sprintf(buf, D_8005B094, &arg1->b, arg1->b.day, arg1->b.month, arg1->b.year + 0x73A);
    return save_confirm_and_save_profile(&D_8009A790, arg1->b.slot, arg1, 0, 0x64C, buf, id, &arg1->b);
}
