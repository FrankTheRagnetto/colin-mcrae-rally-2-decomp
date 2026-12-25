/* car_clear_all_damage_history - At race set-up, empties the stored damage history of every car and resets the timers that space out crash and scraping sounds. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 b[0x25F]; } Rec;
extern Rec *D_800D6F64;
extern s32 D_800DB5E4[];
extern s32 D_800DB5EC[];
extern s32 D_800DB6DC;
void car_clear_damage_history(Rec *);

void car_clear_all_damage_history(void) {
    s32 i;

    i = D_800DB6DC;
    while (--i >= 0) {
        car_clear_damage_history(&D_800D6F64[i]);
    }
    for (i = 0; i < 2; i++) {
        D_800DB5E4[i] = 0;
        D_800DB5EC[i] = 0;
    }
}
