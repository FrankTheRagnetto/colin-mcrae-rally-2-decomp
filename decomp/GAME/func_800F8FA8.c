/* race_get_knockout_short_name - Gives the name of the first or second driver of a knockout match, using a very short form for computer drivers. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 22; } Rec;
extern u8 D_80054B6C[];
extern u8 D_8005B96C[];
extern u8 D_8005B970[];
s8 ai_get_computer_driver(u8);
void *race_get_player_driver_name(s32);
s32 *race_get_rival_short_name(u32);

u8 *race_get_knockout_short_name(Rec *r, s32 arg1) {
    if (arg1 == 0) {
        if (r->a == 0x1F) {
            return D_8005B96C;
        }
        if (ai_get_computer_driver(r->a) != -1) {
            sprintf(D_80054B6C, race_get_rival_short_name(ai_get_computer_driver(r->a)));
        } else {
            sprintf(D_80054B6C, D_8005B970, race_get_player_driver_name(r->a));
        }
    } else if (arg1 == 1) {
        if (r->b == 0x1F) {
            return D_8005B96C;
        }
        if (ai_get_computer_driver(r->b) != -1) {
            sprintf(D_80054B6C, race_get_rival_short_name(ai_get_computer_driver(r->b)));
        } else {
            sprintf(D_80054B6C, D_8005B970, race_get_player_driver_name(r->b));
        }
    }
    return D_80054B6C;
}
