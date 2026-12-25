/* gfx_init_skid_marks - Clears the tyre marks at the start of a race and chooses how coarsely they are joined together: coarser in arcade or when there is more than one car. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 3; u32 mode : 7; u32 hi : 22; } Flags;
extern Flags D_8004C660;
extern s32 D_800D8D58;
void gfx_clear_skid_marks(void);
s16 car_get_count(void);

void gfx_init_skid_marks(void) {
    s32 unused[16];

    gfx_clear_skid_marks();
    if (D_8004C660.mode >= 5 && D_8004C660.mode <= 7) {
        D_800D8D58 = 4;
    } else if (car_get_count() >= 2) {
        D_800D8D58 = 4;
    } else {
        D_800D8D58 = 3;
    }
}
