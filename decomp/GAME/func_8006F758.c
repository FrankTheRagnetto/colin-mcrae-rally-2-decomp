/* race_advance_clock - Moves the race clock on by one step, with a small random wobble so the hundredths look natural; if the time limit is reached the clock is stopped at 59:59.99. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 time, frames; u8 pad[0x18]; u8 over, over2; } Clock;
typedef struct { s16 frames, time; } Lap;
extern Clock D_800DA3DC;
extern Lap D_800E9C28;
u8 race_is_duel_rule_on(void);
s32 rand(s32);

void race_advance_clock(void) {
    s32 r;
    u8 on = 1;

    if (D_800DA3DC.over2 == 0) {
        on = D_800DA3DC.frames <= 0x15F8E;
    }
    if (on) {
        D_800DA3DC.frames++;
        r = rand(0x10000) % 4 - 1;
        D_800DA3DC.time = D_800DA3DC.frames * 200 / 60 + r;
        if (race_is_duel_rule_on()) {
            D_800E9C28.frames++;
            D_800E9C28.time = D_800E9C28.frames * 200 / 60 + r;
        }
    } else {
        D_800DA3DC.over = 1;
        D_800DA3DC.frames = 0x15F90;
        D_800DA3DC.time = 0x57E3F;
    }
}
