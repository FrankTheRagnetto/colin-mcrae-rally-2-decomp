/* snd_start_tyre_sample - Starts one tyre or road sound for a car and remembers which sample it is, whether it is the on-car version, and when it should be swapped for another take, half to three quarters of a second later. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0x1C]; s32 f1C[10]; s32 f44[10]; s32 f6C[10]; u8 f94[0x20]; } Rec;
extern Rec D_800E1FA8[];
extern u8 D_800E1F98[];
s32 rand(void);
s32 race_get_stopwatch(s32);
s32 snd_play_effect(s32, s32);

void snd_start_tyre_sample(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 base = (u32)D_800E1FA8;
    s32 k = arg2 * 4;
    s32 off = arg0 * sizeof(Rec);
    Rec *p = (Rec *)(k + off + base);
    s32 t, n;

    p->f1C[0] = snd_play_effect(arg1, arg3);
    t = race_get_stopwatch(arg0);
    n = rand() % 25 + 50;
    p->f6C[0] = t + n;
    ((Rec *)(arg2 + off + base))->f94[0] = D_800E1F98[arg0];
    p->f44[0] = arg1;
}
