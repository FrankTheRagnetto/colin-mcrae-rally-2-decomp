/* trk_set_stage - Stores which stage of the rally is going to be driven and updates the facts that depend on it, such as whether it is the special stage. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x66C]; u32 lo : 25; u32 level : 5; u32 hi : 2; } State;
extern State D_8004FE54;
void race_update_type_flags(void);

void trk_set_stage(s32 arg0) {
    D_8004FE54.level = arg0;
    race_update_type_flags();
}
