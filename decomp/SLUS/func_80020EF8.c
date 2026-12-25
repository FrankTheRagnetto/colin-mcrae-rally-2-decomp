/* race_set_arcade_race - Stores which of the three races of an arcade group is going to be driven and updates the facts about the race. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x670]; u32 mode : 2; u32 rest : 30; } State;
extern State D_8004FE54;
void race_update_type_flags(void);

void race_set_arcade_race(s32 arg0) {
    D_8004FE54.mode = arg0;
    race_update_type_flags();
}
