/* save_write_settings - Saves the game settings, records and unlocks to the memory card when the player asks, stamped with a check code so that a damaged file can be recognised. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 magic; s32 size; u32 k1; u32 k2; u8 p[0x1390]; u32 n1; u32 n2; } Save;
extern u8 D_80054B6C[];
extern u8 D_8005B474[];
extern u8 D_8005B480[];
extern u8 D_8005B490[];
extern u8 D_8005B498[];
extern u8 D_8005B4B8[];
extern u8 D_8005B4D0[];
Save *save_get_settings_block(void);
s32 rand(void);
s32 menu_get_active_pad(void);
void sprintf(void *, void *, s32);
void puts(void *);
void save_write_file_window(void *, s32, void *, s32, s32, void *, s32, s32);

void save_write_settings(void) {
    u8 a[0x20];
    u8 b[0x20];
    Save *p;
    s32 h;

    p = save_get_settings_block();
    h = menu_get_active_pad();
    p->magic = 0x426C15B2;
    p->size = 0x13A8;
    p->k1 = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0xAA000000;
    p->k2 = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0x69000000;
    p->n1 = ~p->k1;
    p->n2 = ~p->k2;
    sprintf(D_80054B6C, D_8005B498, 0x13A8);
    puts(D_80054B6C);
    sprintf(a, D_8005B474, (s32)D_8005B480);
    sprintf(b, D_8005B4B8, (s32)D_8005B4D0);
    save_write_file_window(a, -1, p, 0, 0x13A8, b, h, 0);
    puts(D_8005B490);
}

