/* hud_reset_speedo - Puts the speedometer and rev counter of both players back to zero for a new run and chooses again which style to show. */
typedef int s32; typedef unsigned int u32;
extern s32 D_800E23EC[];
extern s32 D_800E23F8[];
extern s32 D_800E2400[];
extern s32 D_800E2408[];
extern s32 D_800E2410[];
extern s32 D_800E2440[];
extern s32 D_800E246C[];
extern s32 D_800E2478[];
void hud_choose_speedo_style();

void hud_reset_speedo(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_800E2400[i] = -1;
        D_800E2410[i] = 0;
        D_800E23F8[i] = 0;
        D_800E23EC[i] = 0;
        D_800E2408[i] = 0;
        D_800E2440[i] = 0;
        D_800E246C[i] = 0;
        D_800E2478[i] = 0;
    }
    hud_choose_speedo_style();
}
