/* save_check_secret_name - Compares the name just typed with the fifteen secret names; if one matches, switches its bonus on, or off if it was already on. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } Entry;
typedef struct { u8 pad0[0x1C]; char name[0x630]; } Slot;
extern Entry D_8004E050[];
extern Slot D_8004E354[];
extern char *D_80090D7C[];
u8 save_toggle_secret_name(s32);

static inline u8 same(Slot *slot, char *name) {
    text_to_lowercase(name);
    if (strcmp(name, slot->name) == 0) {
        return 1;
    }
    return 0;
}

u8 save_check_secret_name(s32 arg0, u8 *arg1) {
    u8 found = 0;
    s32 i;

    for (i = 0; i < 15; i++) {
        if (same(&D_8004E354[D_8004E050[arg0].slot], D_80090D7C[i])) {
            *arg1 = save_toggle_secret_name(i);
            found = 1;
            break;
        }
    }
    return found;
}
