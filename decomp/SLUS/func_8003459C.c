/* sys_run_stage_drawing - Each turn, runs the drawing part of the current stage for every entry of a stage machine; skips one turn when asked. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 type; u8 p1[7]; } Item;
typedef struct Menu Menu;
typedef struct { s32 x0; void (*fn)(Menu *, u8); } Kind;
struct Menu { u8 count; Item *items; Kind *kinds; };
extern u8 D_80049ED0;

void sys_run_stage_drawing(Menu *arg0) {
    u8 i;

    if (D_80049ED0 == 0) {
        for (i = 0; i < arg0->count; i++) {
            if (arg0->kinds[arg0->items[i].type].fn != 0) {
                arg0->kinds[arg0->items[i].type].fn(arg0, i);
            }
        }
    } else {
        D_80049ED0 = 0;
    }
}
