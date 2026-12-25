/* trk_show_objects_for_view - In two-player races, before drawing each player's view, raises or sinks each knock-down object so that everyone sees only the ones still standing for them. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x0, x4, y; } Obj;
typedef struct { Obj *o; s32 x4; } Ent;
extern s32 D_800DEAC4;
extern u8 *D_800DEADC;
extern Ent *D_800DEAE4;
extern u8 *D_800DEAFC;
u8 race_get_view_count(void);
void trk_set_knocked_draw_order(s32);

void trk_show_objects_for_view(s32 arg0) {
    s32 i, m, on;

    if (race_get_view_count() >= 2) {
        m = 1 << arg0;
        do { } while (0);
        for (i = 0; i < D_800DEAC4; i++) {
            on = m & D_800DEADC[i];
            if ((on && !D_800DEAFC[i]) || (!on && D_800DEAFC[i])) {
                if (on) {
                    D_800DEAE4[i].o->y += 0x3E80000;
                    D_800DEAFC[i] = 1;
                } else {
                    D_800DEAE4[i].o->y -= 0x3E80000;
                    D_800DEAFC[i] = 0;
                }
            }
        }
    } else {
        trk_set_knocked_draw_order(arg0);
    }
}
