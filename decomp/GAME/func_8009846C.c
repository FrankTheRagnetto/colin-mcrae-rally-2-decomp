/* car_rebuild_damage - Rebuilds a car's damage from the stored record: starts from a clean body, repeats every remembered knock without sound, then reloads part wear and missing parts. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 b[12]; s8 next; } Node;
typedef struct { Node nodes[20]; u8 unk104, unk105; u8 pad106[0x106]; u8 unk20C[0x22]; u8 unk22E[4]; u8 unk232[3]; u8 pad235[0x2A]; } Save;
typedef struct {
    u8 pad0[0x350]; s32 unk350[0x22]; s32 unk3D8; u8 pad3DC[0x10]; s32 unk3EC, unk3F0, unk3F4, unk3F8, unk3FC, unk400, unk404, unk408;
    u8 pad40C[0x5C]; u8 unk468; u8 pad469[0x12]; u8 unk47B[4]; u8 unk47F[3]; u8 pad482[2];
} State;
typedef struct { u8 pad0[0x580]; Vec unk580; u8 pad58C[0xC]; Vec unk598; u8 pad5A4[0x516]; s8 unkABA; } Car;
extern State *D_800D6F60;
extern Save *D_800D6F64;
s32 math_div_fixed(s32, s32);
void car_update_panel_visibility(Car *, s32, u8);
void car_reset_loose_panels(Car *);
void car_reset_aerial(s32, s32, u8);
void car_handle_impact(Car *, s32, s32, s32, s32, s32);
void car_unpack_impact(void *);
void car_apply_damage_to_parts(Car *);
void car_break_small_parts(Car *, s32);
void car_restore_body_shape(Car *);

void car_rebuild_damage(Car *arg0) {
    State *st = &D_800D6F60[arg0->unkABA];
    Save *sv = &D_800D6F64[arg0->unkABA];
    Vec a, b;
    Node *n;
    s32 i;

    car_reset_loose_panels(arg0);
    car_restore_body_shape(arg0);
    st->unk3EC = 0;
    st->unk3F0 = 0;
    st->unk3F4 = 0;
    st->unk3F8 = 0;
    st->unk404 = 0x10000;
    st->unk408 = 0;
    st->unk3D8 = 0;
    st->unk3FC = 0x10000;
    st->unk400 = 0x10000;
    st->unk468 = 0;
    a = arg0->unk598;
    b = arg0->unk580;
    n = &sv->nodes[sv->unk105];
    if (sv->unk104 != 0) {
        while (n != 0) {
            car_unpack_impact(n);
            car_handle_impact(arg0, 0, 0, 0, 0, 1);
            if (n->next == -1) {
                n = 0;
            } else {
                n = &sv->nodes[n->next];
            }
        }
    }
    arg0->unk598 = a;
    arg0->unk580 = b;
    for (i = 0; i < 0x22; i++) {
        st->unk350[i] = sv->unk20C[i] << 16;
        st->unk350[i] = math_div_fixed(st->unk350[i], 0xFF0000);
    }
    for (i = 0; i < 3; i++) {
        st->unk47F[i] = sv->unk232[i];
        car_reset_aerial(arg0->unkABA, i, st->unk47F[i]);
    }
    for (i = 0; i < 4; i++) {
        st->unk47B[i] = sv->unk22E[i];
        car_update_panel_visibility(arg0, i, st->unk47B[i]);
    }
    car_apply_damage_to_parts(arg0);
    car_break_small_parts(arg0, 1);
}
