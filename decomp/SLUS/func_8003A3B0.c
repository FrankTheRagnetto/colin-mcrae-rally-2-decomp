/* CdControlB - Sony library function (LIBCD). */
typedef unsigned char u8; typedef int s32;
extern s32 D_8004A078[];
extern s32 D_8004B428;
extern u8 D_8004B434;
s32 CD_cw_v5(u8, u8 *, u8 *, s32);
s32 CD_sync_v4(s32, u8 *);

static inline s32 cmd(u8 com, u8 *param, u8 *result) {
    s32 old = D_8004B428;
    s32 i;

    for (i = 3; i != -1; i--) {
        D_8004B428 = 0;
        if (com != 1 && (D_8004B434 & 0x10)) {
            CD_cw_v5(1, 0, 0, 0);
        }
        if (param == 0 || D_8004A078[com] == 0 || CD_cw_v5(2, param, result, 0) == 0) {
            D_8004B428 = old;
            if (CD_cw_v5(com, param, result, 0) == 0) {
                return 0;
            }
        }
    }
    D_8004B428 = old;
    return -1;
}

s32 CdControlB(u8 arg0, u8 *arg1, u8 *arg2) {

    return cmd(arg0, arg1, arg2) ? 0 : CD_sync_v4(0, arg2) == 2;

}
