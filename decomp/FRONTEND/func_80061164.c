/* menu_set_extra_entry_open - Switches on the hidden extra entry of the main menu, earned by driving for more than 30 minutes in total. (a best reading, not sure) */
typedef unsigned int u32; typedef int s32;
typedef struct { char pad[0x18]; u32 a:22; u32 b:1; u32 c:9; } S;
extern S D_8004C64C;
void menu_set_extra_entry_open(s32 arg0) {
    D_8004C64C.b = arg0;
}
