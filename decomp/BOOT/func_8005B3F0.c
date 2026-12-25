/* sys_boot_state_leave - Start-up stage that hands over to the piece that tidies up and leaves the start-up program. */
typedef unsigned char u8; typedef int s32;
extern void sys_leave_boot_program(s32, s32);
void sys_boot_state_leave(s32 arg0, u8 arg1) {
    sys_leave_boot_program(arg0, arg1);
}
