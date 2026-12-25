/* menu_service_is_warning_lit - Tells whether the flashing warning is in its bright moment right now; it switches every tenth of a second. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern u8 D_80077C40;
extern u32 D_80077C44;
u32 sys_get_clock_hundredths(void);

s32 menu_service_is_warning_lit(void) {
    if (D_80077C40 != 0) {
        return (((sys_get_clock_hundredths() - D_80077C44) / 10) & 1) ^ 1;
    }
    return 0;
}
