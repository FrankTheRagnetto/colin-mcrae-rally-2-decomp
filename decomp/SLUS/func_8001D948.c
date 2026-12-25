/* save_set_championship_trophy - Stores a player's championship trophy for the present difficulty, if it is better than the one they had. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u32 lo : 18; u32 grp : 4; u32 hi : 10; u8 pad[0x2C]; } E;
typedef struct { u32 a : 2; u32 b : 2; u32 c : 2; u32 hi : 26; u8 pad[0x648]; } G;
extern E D_8004E050[];
extern G D_8004E97C[];
u8 race_get_difficulty(void);
void save_count_new_trophy(s32);

void save_set_championship_trophy(s32 arg0, s32 arg1) {
    G *g = &D_8004E97C[D_8004E050[arg0].grp];
    u32 n = 3 - arg1;

    switch (race_get_difficulty()) {
    case 0:
        if (g->a < n) {
            g->a = n;
            save_count_new_trophy(arg0);
        }
        break;
    case 1:
        if (g->b < n) {
            g->b = n;
            save_count_new_trophy(arg0);
        }
        break;
    case 2:
        if (g->c < n) {
            g->c = n;
            save_count_new_trophy(arg0);
        }
        break;
    }
}
