/* sys_run_current_program - Runs one turn of the part of the game that is active (start-up, menus, intro, service area or race), loading that part from the disc first when it has changed. */
typedef int s32;
extern s32 D_800499E4;
extern s32 D_800499E8;
s32 sys_get_program(void);
void sys_load_program_part(s32);
s32 menu_run_state_machine(void);
s32 func_8005AE98(void);
s32 func_8005B950(void);
s32 func_8006E324(void);
s32 func_800704CC(void);

s32 sys_run_current_program(void) {
    D_800499E8 = sys_get_program();
    if (D_800499E8 != D_800499E4) {
        switch (D_800499E8) {
        case 0:
            sys_load_program_part(0);
            break;
        case 4:
            sys_load_program_part(4);
            break;
        case 1:
            sys_load_program_part(2);
            break;
        case 2:
            sys_load_program_part(1);
            break;
        case 3:
            sys_load_program_part(3);
            break;
        }
        D_800499E4 = D_800499E8;
    }
    switch (D_800499E8) {
    case 0:
        return func_8005B950();
    case 1:
        return menu_run_state_machine();
    case 2:
        return func_8005AE98();
    case 4:
        return func_8006E324();
    case 3:
        return func_800704CC();
    }
    return 0;
}
