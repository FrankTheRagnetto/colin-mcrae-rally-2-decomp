/* trk_load_start_spots - Takes the stage's start places and start direction from the loaded stage file. */
typedef int s32;
extern s32 D_800DAF30;
extern s32 D_800DAF44;
extern s32 D_800DAF48;
s32 cd_take_next_pack_item(void);
s32 sys_cleanup_do_nothing(void);
void sys_register_cleanup(s32 (*)(void), s32);

void trk_load_start_spots(void) {
    s32 p, t;
    s32 *q;

    t = cd_take_next_pack_item();
    q = &D_800DAF30;
    p = t;
    *q = p;
    if (p != 0) {
        D_800DAF44 = p;
        D_800DAF48 = p + 0x18;
        sys_register_cleanup(sys_cleanup_do_nothing, 0);
    }
    p = 0; /* dead: keeps p alive past the if, so cse prefers p to t */
}
