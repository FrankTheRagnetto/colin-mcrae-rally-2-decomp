/* car_show_remaining_parts - Shows the body parts the car still has and hides the ones it lost in the last stage. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0xB5]; u8 on; } Item;
typedef struct {
    u8 pad0[0x3C];
    Item *items[139];
    u8 pad268[2];
    u8 count;
    u8 flags[15];
    u8 active;
    u8 pad27B;
} Menu; /* 0x27C */
extern Menu D_8007A150[];

void car_show_remaining_parts(s32 arg0) {
    s32 i;
    Menu *m = &D_8007A150[arg0];

    if (m->active) {
        for (i = 0; i < m->count; i++) {
            if (m->flags[i]) {
                m->items[i]->on = 0xFF;
            } else {
                m->items[i]->on = 0;
            }
        }
    }
}
