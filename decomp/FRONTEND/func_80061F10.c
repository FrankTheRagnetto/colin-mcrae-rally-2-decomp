/* save_poll_memory_cards - Watches both memory card slots while the profile list is open: reads a newly seen card, then checks the two slots in turn and starts again when a card is put in or pulled out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_8004E048[];
extern s32 D_8004FE04[];
extern s32 D_80090DB8;
extern s32 D_80090DBC;
extern u8 D_80090DC0;
s32 save_start_card_check(s32);
s32 save_poll_card_check(s32 *);
s32 save_list_card_profiles(s32);
void menu_enable_card_entries(void);

void save_poll_memory_cards(void) {
    s32 st;
    s32 i;

    for (i = 0; i < 2; i++) {
        switch (D_8004FE04[i]) {
        case 0:
            D_8004FE04[i] = 1;
            break;
        case 1:
            D_8004FE04[i] = 2;
            break;
        case 2:
            D_8004FE04[i] = save_list_card_profiles(i);
            menu_enable_card_entries();
            break;
        case 3:
        case 4:
        default:
            if (i == D_80090DBC) {
                if (D_80090DC0 == 0) {
                    if (save_start_card_check(i)) {
                        D_80090DC0 = 1;
                        D_80090DB8 = 0;
                    } else {
                        D_80090DBC ^= 1;
                    }
                } else if (save_poll_card_check(&st)) {
                    if ((st == 1 && D_8004E048[i] != 1) || (st != 1 && D_8004E048[i] == 1)) {
                        D_8004FE04[i] = 0;
                        D_8004E048[i] = st;
                    }
                    D_80090DC0 = 0;
                    D_80090DBC ^= 1;
                } else {
                    D_80090DB8++;
                    if (D_80090DB8 > 30) {
                        D_80090DC0 = 0;
                    }
                }
            }
            break;
        }
    }
}
