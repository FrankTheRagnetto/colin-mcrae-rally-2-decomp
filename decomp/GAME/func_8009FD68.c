/* car_read_controls - Clears a car's controls for this tick and fills them again: from the player's pad, or from the computer driver when no pad is attached to that car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct {
    u8 pad0[0x1B0]; s8 unk1B0; s8 unk1B1; s8 unk1B2; s8 unk1B3; s8 unk1B4; s8 unk1B5; s8 unk1B6;
    u8 pad1B7[0xABA - 0x1B7]; s8 unkABA; u8 padABB[0xAE8 - 0xABB]; s32 unkAE8; u8 padAEC[0xB00 - 0xAEC]; u8 unkB00;
} Obj;
extern Obj *D_800DE430;
s32 car_get_active_list();
Obj *car_get(s32);
u8 race_has_opponents_on_track();
s32 race_get_game_mode();
s8 car_get_pad_port();
u8 race_has_rival_cars();
s32 ai_drive_rival_car();
s32 car_read_player_pad();
s32 car_engage_first_gear();

void car_read_controls(s32 arg0) {
    s8 id;
    Obj *p;

    p = car_get(*(s16 *)((arg0 * 2) + car_get_active_list()));
    D_800DE430 = p;
    p->unk1B6 = 0;
    p->unk1B5 = 0;
    p->unk1B4 = 0;
    p->unk1B3 = 0;
    p->unk1B2 = 0;
    p->unk1B1 = 0;
    p->unk1B0 = 0;
    if (race_has_opponents_on_track()) {
        race_get_game_mode();
    }
    id = car_get_pad_port(D_800DE430->unkABA);
    if (id == -1) {
        if (race_has_rival_cars()) {
            ai_drive_rival_car(D_800DE430, arg0, 0);
        }
    } else {
        car_read_player_pad(arg0, id);
    }
    if ((D_800DE430->unkB00 == 0) && (D_800DE430->unkAE8 != 1)) {
        car_engage_first_gear(D_800DE430);
    }
    D_800DE430->unkB00 = 1;
}
