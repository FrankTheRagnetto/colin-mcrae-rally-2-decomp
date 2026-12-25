/* car_set_rally_default_setups - Gives all four players the standard car set-up for the current rally, and moves to the next tyre when a fixed bad weather has been chosen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s8 a, b, c, d, e, f, g; } B7;
typedef struct { u8 p[0x53C]; u32 f53C; u8 q[0x118]; u8 f658; } G;
extern B7 D_80049960[];
extern G D_8004FE54;
B7 *car_get_player_setup(s32);
u8 track_get_rally(void);

void car_set_rally_default_setups(void) {
    s32 i;
    B7 *p;

    for (i = 0; i < 4; i++) {
        p = car_get_player_setup(i);
        *p = D_80049960[track_get_rally()];
        if (D_8004FE54.f658 != 0 && D_8004FE54.f53C >= 3) {
            if ((p->a & 1) == 0 && p->a != 6) {
                p->a++;
            }
        }
    }
}

