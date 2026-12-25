/* save_set_rally_trophy - Stores a player's trophy for one of the eight rallies at the present difficulty, if it is better than the one they had. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18, slot : 4, hi : 10; u32 p[11]; } R;
typedef struct {
    u32 lo : 16, a0 : 2, a1 : 2, a2 : 2, a3 : 2, a4 : 2, a5 : 2, a6 : 2, a7 : 2;
    u32 b0 : 2, b1 : 2, b2 : 2, b3 : 2, b4 : 2, b5 : 2, b6 : 2, b7 : 2, c0 : 2, c1 : 2, c2 : 2, c3 : 2, c4 : 2, c5 : 2, c6 : 2, c7 : 2;
    u8 pad8[0x644];
} Car;
extern R D_8004E050[];
extern Car D_8004E97C[];
u8 race_get_difficulty(void);
void save_count_new_trophy(s32);

void save_set_rally_trophy(s32 arg0, s32 arg1, s32 arg2) {
    Car *p = &D_8004E97C[D_8004E050[arg0].slot];
    u32 n = 3 - arg2;

    switch (race_get_difficulty()) {
    case 0:
        switch (arg1) {
        case 0:
            if (p->a0 < n) {
                p->a0 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 1:
            if (p->a1 < n) {
                p->a1 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 2:
            if (p->a2 < n) {
                p->a2 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 3:
            if (p->a3 < n) {
                p->a3 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 4:
            if (p->a4 < n) {
                p->a4 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 5:
            if (p->a5 < n) {
                p->a5 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 6:
            if (p->a6 < n) {
                p->a6 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 7:
            if (p->a7 < n) {
                p->a7 = n;
                save_count_new_trophy(arg0);
            }
            break;
        }
        break;
    case 1:
        switch (arg1) {
        case 0:
            if (p->b0 < n) {
                p->b0 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 1:
            if (p->b1 < n) {
                p->b1 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 2:
            if (p->b2 < n) {
                p->b2 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 3:
            if (p->b3 < n) {
                p->b3 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 4:
            if (p->b4 < n) {
                p->b4 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 5:
            if (p->b5 < n) {
                p->b5 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 6:
            if (p->b6 < n) {
                p->b6 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 7:
            if (p->b7 < n) {
                p->b7 = n;
                save_count_new_trophy(arg0);
            }
            break;
        }
        break;
    case 2:
        switch (arg1) {
        case 0:
            if (p->c0 < n) {
                p->c0 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 1:
            if (p->c1 < n) {
                p->c1 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 2:
            if (p->c2 < n) {
                p->c2 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 3:
            if (p->c3 < n) {
                p->c3 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 4:
            if (p->c4 < n) {
                p->c4 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 5:
            if (p->c5 < n) {
                p->c5 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 6:
            if (p->c6 < n) {
                p->c6 = n;
                save_count_new_trophy(arg0);
            }
            break;
        case 7:
            if (p->c7 < n) {
                p->c7 = n;
                save_count_new_trophy(arg0);
            }
            break;
        }
        break;
    }
}
