/* menu_finish_all_effects - Jumps every opening effect straight to its end, so everything on the screen is shown complete at once. */
typedef int s32;
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } E;
extern s32 D_8007CD7C;
extern E D_8007CD80[];

void menu_finish_all_effects(void) {
    s32 i;

    for (i = 0; i < D_8007CD7C; i++) {
        D_8007CD80[i].unk0 = 0x10000;
        D_8007CD80[i].unkC = 2;
    }
}
