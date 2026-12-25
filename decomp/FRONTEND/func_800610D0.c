/* menu_remember_rally_and_stage - Remembers the rally and stage about to be raced, so the menus can point to them next time. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct {
    u8 pad[0x14];
    u32 lo : 23;
    u32 a : 4;
    u32 b : 4;
    u32 hi : 1;
} S;
extern S D_8004C64C;

void menu_remember_rally_and_stage(s32 arg0, s32 arg1) {
    D_8004C64C.a = arg0;
    D_8004C64C.b = arg1;
}
