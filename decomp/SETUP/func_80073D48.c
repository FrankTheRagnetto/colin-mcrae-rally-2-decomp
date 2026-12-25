/* menu_update_effects - Moves all running opening effects forward by the clock, marks the finished ones, and updates the pulsing highlight colour. */
typedef int s32;
typedef struct { s32 val, dur, start, state, type; } Anim;
extern s32 D_8007CD7C;
extern Anim D_8007CD80[];
s32 sys_get_clock_hundredths(void);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
s32 func_8003E284(s32);
void menu_update_highlight_pulse(void);

void menu_update_effects(void) {
    s32 i, t;

    for (i = 0; i < D_8007CD7C; i++) {
        if (D_8007CD80[i].state == 1) {
            t = sys_get_clock_hundredths() - D_8007CD80[i].start;
            if (t >= D_8007CD80[i].dur) {
                D_8007CD80[i].state = 2;
                D_8007CD80[i].val = 0x10000;
            } else {
                D_8007CD80[i].val = math_div_fixed(t << 16, D_8007CD80[i].dur << 16);
                switch (D_8007CD80[i].type) {
                case 1:
                    D_8007CD80[i].val = math_mul_fixed(D_8007CD80[i].val, D_8007CD80[i].val);
                    break;
                case 2:
                    D_8007CD80[i].val = func_8003E284(D_8007CD80[i].val) * 4;
                    break;
                }
            }
        }
    }
    menu_update_highlight_pulse();
}
