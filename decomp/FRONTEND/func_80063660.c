/* save_get_best_rally_result - Tells the best result a driver has in one of the eight rallies at one difficulty, from nothing up to first place, for the driver's record page. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:18, b:4, c:10; u8 pad[0x2C]; } Slot;
typedef struct {
    u32 pad0:16, a0:2, a1:2, a2:2, a3:2, a4:2, a5:2, a6:2, a7:2;
    u32 b0:2, b1:2, b2:2, b3:2, b4:2, b5:2, b6:2, b7:2, c0:2, c1:2, c2:2, c3:2, c4:2, c5:2, c6:2, c7:2;
    u8 pad8[0x644];
} Prof;
extern Slot D_8004E050[];
extern Prof D_8004E97C[];

u32 save_get_best_rally_result(s32 arg0, u32 arg1, s32 arg2) {
    Prof *p = &D_8004E97C[D_8004E050[arg0].b];

    switch (arg2) {
    case 0:
        switch (arg1) {
        case 0:
            return p->a0;
        case 1:
            return p->a1;
        case 2:
            return p->a2;
        case 3:
            return p->a3;
        case 4:
            return p->a4;
        case 5:
            return p->a5;
        case 6:
            return p->a6;
        case 7:
            return p->a7;
        }
        break;
    case 1:
        switch (arg1) {
        case 0:
            return p->b0;
        case 1:
            return p->b1;
        case 2:
            return p->b2;
        case 3:
            return p->b3;
        case 4:
            return p->b4;
        case 5:
            return p->b5;
        case 6:
            return p->b6;
        case 7:
            return p->b7;
        }
        break;
    case 2:
        switch (arg1) {
        case 0:
            return p->c0;
        case 1:
            return p->c1;
        case 2:
            return p->c2;
        case 3:
            return p->c3;
        case 4:
            return p->c4;
        case 5:
            return p->c5;
        case 6:
            return p->c6;
        case 7:
            return p->c7;
        }
        break;
    }
    return 0;
}
