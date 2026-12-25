/* sys_boot_state_wait - Start-up stage that hands over to the short pause before start-up goes on. */
typedef unsigned char u8; typedef int s32;
extern void sys_boot_wait_six_turns(s32 arg0, u8 arg1);
void sys_boot_state_wait(s32 arg0, u8 arg1) {
    sys_boot_wait_six_turns(arg0, arg1);
}
