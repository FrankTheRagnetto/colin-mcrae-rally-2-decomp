/* race_advance_to_next_stage - After a stage, moves on to the next stage or the next rally, and says no when the rally or championship is over. The closing scene opens only if a player finished in the first six. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 20; u32 a : 5; u32 b : 5; u32 hi : 2; } BITS;
typedef struct { u8 pad[0x66C]; BITS f; } S;
extern S D_8004FE54;
extern BITS D_800504C0;
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
u8 race_get_view_count(void);
s32 race_get_rally_place(s32);
s32 func_800CC6B8(s32);
void race_update_type_flags(void);

static inline u8 any(void) {
    u8 found = 0;
    s32 i;

    for (i = 0; i < race_get_view_count(); i++) {
        if (race_get_rally_place(func_800CC6B8(i)) < 6) {
            found = 1;
            break;
        }
    }
    return found;
}

s32 race_advance_to_next_stage(void) {
    u8 mode = race_get_game_mode();
    u8 k = race_get_difficulty();
    s32 a = D_800504C0.a;
    u8 max;

    if (k == 0) {
        max = !(a & 1) ? 4 : 5;
    } else if (k == 1) {
        max = !(a & 1) ? 8 : 9;
    } else {
        max = !(a & 1) ? 10 : 11;
    }

    if (mode < 2) {
        D_8004FE54.f.b++;
        if (D_8004FE54.f.b == max || D_8004FE54.f.b > 10) {
            if (mode == 1) {
                return 0;
            }
            D_8004FE54.f.a++;
            if (D_8004FE54.f.a == 8) {
                if (!any()) {
                    return 0;
                }
            } else if (D_8004FE54.f.a != 9) {
                D_8004FE54.f.b = 0;
            } else {
                return 0;
            }
        } else if (D_8004FE54.f.b + 1 == max && (D_8004FE54.f.a & 1)) {
            D_8004FE54.f.b = 10;
        }
        race_update_type_flags();
        return 1;
    }
    return 0;
}
