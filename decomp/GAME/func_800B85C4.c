/* replay_create_recording - Sets aside memory for a new, empty recording with room for a chosen number of control changes. At most five can be made. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; u8 p[0x20]; s16 w, h, unk2C; } O;

extern u8 D_800D7248;
extern s32 D_800E14D4;
extern O *D_800E14E4[];
void replay_free_all_recordings(void);
void replay_link_recording(O *, s32);
void sys_register_cleanup(void (*)(void), s32);
O *sys_alloc_memory(s32);

O *replay_create_recording(s16 w, s16 h, u8 mode) {
    O *o = 0;
    O *t;
    s32 n, s;
    u8 i;

    if (D_800D7248 == 0) {
        sys_register_cleanup(replay_free_all_recordings, 0);
        D_800D7248 = 1;
    }
    if (D_800E14D4 != 5) {
        if (mode) {
            n = (w * 0xA00 - w) * 4;
        } else {
            n = (w * 0x18 - w) * 4;
        }
        s = w * h * 4 + 0x3C;
        t = sys_alloc_memory(n + s + w * 2);
        if (t != 0) {
            o = t;
            o->b7 = mode;
            o->w = w;
            o->h = h;
            replay_link_recording(o, 0);
            o->b1 = 0;
            o->b3 = 0;
            o->b5 = 0;
            o->b6 = 0;
            o->unk2C = 0;
            for (i = 0; i < 5; i++) {
                if (D_800E14E4[i] == 0) {
                    D_800E14E4[i] = o;
                    break;
                }
            }
            D_800E14D4++;
        }
    }
    return o;
}
