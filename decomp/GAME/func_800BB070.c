/* race_end_knockout_if_over - Checks whether the challenge is over, because the final has been run or no human driver won a duel in the round. If so it resets the knockout screen and says yes. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u32 lo : 23; u32 flag : 1; u32 hi : 8; } S;
extern u8 D_800D7253;
extern s32 D_800D725C;
S *race_get_knockout_bracket(void);
void gfx_enable_background_fill();
void sys_set_program(s32);

s32 race_end_knockout_if_over(void) {
    S *s = race_get_knockout_bracket();

    if (s->flag || D_800D7253 == 0) {
        gfx_enable_background_fill(0);
        D_800D725C = 0;
        s->flag = 0;
        sys_set_program(1);
        return 1;
    }
    return 0;
}
