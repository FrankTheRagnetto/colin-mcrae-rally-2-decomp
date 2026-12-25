/* race_get_knockout_driver_name - Gives the full name of the first or second driver of a knockout match, human or computer. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:5; u32 b:5; u32 c:1; u32 d:2; u32 e:19; } Pair;
extern u8 D_80054B6C[];
extern u8 D_8005B96C[];
extern u8 D_8005B970[];
s8 ai_get_computer_driver(u8);
s32 race_get_player_driver_name(s32);
void *race_get_rival_driver_name(s32);
int sprintf();

u8 *race_get_knockout_driver_name(Pair *arg0, s32 arg1) {
    if (arg1 == 0) {
        if (arg0->a == 0x1F) {
            return D_8005B96C;
        }
        if (ai_get_computer_driver(arg0->a) != -1) {
            sprintf(D_80054B6C, race_get_rival_driver_name(ai_get_computer_driver(arg0->a)));
        } else {
            sprintf(D_80054B6C, D_8005B970, race_get_player_driver_name(arg0->a));
        }
    } else if (arg1 == 1) {
        if (arg0->b == 0x1F) {
            return D_8005B96C;
        }
        if (ai_get_computer_driver(arg0->b) != -1) {
            sprintf(D_80054B6C, race_get_rival_driver_name(ai_get_computer_driver(arg0->b)));
        } else {
            sprintf(D_80054B6C, D_8005B970, race_get_player_driver_name(arg0->b));
        }
    }
    return D_80054B6C;
}
