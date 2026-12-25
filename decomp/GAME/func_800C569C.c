/* snd_finish_surface_change - Ends the half-second blend between two kinds of ground: stops the old surface's sounds and makes the new ones the current ones. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b; } P;
typedef struct { u8 p0[0x1C]; P p[5]; P q[5]; u8 p1[0xB4 - 0x6C]; } Ch;
typedef struct { u8 pad[0xA8]; u32 kind; } Ev;
extern s32 D_800E1D98[];
extern s32 D_800E1DB8[];
extern s32 D_800E1E98[];
extern s32 D_800E1EB8[];
extern Ch D_800E1FA8[];
void snd_stop_effect(s32);
u8 snd_is_simple_mix(void);
void snd_move_tyre_slot(s32, s32, s32);

static inline void stop(s32 i, s32 k) {
    D_800E1FA8[i].q[k].a = -1;
    snd_stop_effect(D_800E1FA8[i].p[k].a);
    D_800E1FA8[i].p[k].a = -1;
}

void snd_finish_surface_change(s32 i, Ev *ev) {
    switch (ev->kind) {
    case 0:
        break;
    case 2:
        snd_move_tyre_slot(i, 4, 5);
        snd_move_tyre_slot(i, 6, 7);
        break;
    case 7:
        if (!snd_is_simple_mix()) stop(i, 2);
        snd_move_tyre_slot(i, 4, 5);
        snd_move_tyre_slot(i, 6, 7);
        break;
    case 11:
        if (!snd_is_simple_mix()) {
            stop(i, 2);
            stop(i, 3);
        }
        snd_move_tyre_slot(i, 4, 5);
        break;
    case 12:
        if (!snd_is_simple_mix()) {
            stop(i, 2);
            stop(i, 3);
        }
        snd_move_tyre_slot(i, 4, 5);
        snd_move_tyre_slot(i, 6, 7);
        break;
    case 17:
        snd_move_tyre_slot(i, 4, 5);
        snd_move_tyre_slot(i, 6, 7);
        break;
    case 6:
    case 21:
        if (!snd_is_simple_mix()) stop(i, 2);
        snd_move_tyre_slot(i, 4, 5);
        break;
    case 22:
        snd_move_tyre_slot(i, 4, 5);
        snd_move_tyre_slot(i, 6, 7);
        break;
    case 1:
    case 4:
    case 9:
    case 14:
    case 16:
    case 19:
    case 24:
        snd_move_tyre_slot(i, 4, 5);
        break;
    }
    D_800E1E98[i] = D_800E1EB8[i];
    D_800E1D98[i] = D_800E1DB8[i];
    D_800E1EB8[i] = 0;
    D_800E1DB8[i] = 0;
}
