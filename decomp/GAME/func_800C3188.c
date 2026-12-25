/* snd_move_tyre_slot - Hands a playing tyre sound over from one place to another in a car's list and leaves the old place empty. */
typedef int s32;
typedef struct { s32 pad0[7]; s32 a[10]; s32 b[28]; } Entry;
extern Entry D_800E1FA8[];

void snd_move_tyre_slot(s32 arg0, s32 arg1, s32 arg2) {
    D_800E1FA8[arg0].b[arg1] = D_800E1FA8[arg0].b[arg2];
    D_800E1FA8[arg0].a[arg1] = D_800E1FA8[arg0].a[arg2];
    D_800E1FA8[arg0].b[arg2] = D_800E1FA8[arg0].a[arg2] = -1;
}
