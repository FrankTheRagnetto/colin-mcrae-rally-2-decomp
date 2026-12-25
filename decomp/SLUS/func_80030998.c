/* pad_update_all - Reads all the controllers once per tick and winds down their vibration. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct {
    u8 pad[0x68];
    u32 a : 8; u32 b : 8; u32 c : 8; u32 x : 1; u32 y : 1; u32 z : 1; u32 rest : 5;
} S;
void pad_read_controller(s32);
S *pad_get_state(s32);

void pad_update_all(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pad_read_controller(i);
    }
    for (i = 0; i < 8; i++) {
        S *p = pad_get_state(i);

        if (p->x && p->y) {
            if (p->z) {
                p->a = 1;
                p->z = 0;
            } else {
                p->a = 0;
            }
            if (p->b > p->c) {
                p->b -= p->c;
            } else {
                p->b = 0;
                p->c = 0;
                p->y = 0;
            }
        } else {
            p->a = 0;
            p->b = 0;
            p->c = 0;
            p->z = 0;
        }
    }
}
