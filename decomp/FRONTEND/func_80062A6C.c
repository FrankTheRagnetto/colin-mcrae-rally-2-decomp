/* save_load_profile_for_driver - Loads the profile of one particular driver from a memory card, needed when a saved championship is resumed, and gives it to that player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s8 c[13]; } Name;
typedef struct { u32 b0 : 8; u32 b8 : 4; u32 b12 : 4; u32 b16 : 5; u32 b21 : 1; u32 b22 : 6; u32 b28 : 2; u32 b30 : 2; } Bits; //=4
typedef struct { u32 a : 5; u32 b : 1; u32 c : 1; u32 d : 8; u32 e : 17; } Opt; //=4
typedef struct {
    u8 p0[0x10];
    s32 name;
    Bits bits;
    u8 x18;
    u8 x19;
    u8 x1A;
    u8 p1[0x35];
    Opt opt;
    u8 p2[0x5F8];
} Slot;
typedef struct { u32 a : 6; u32 b6 : 7; u32 b13 : 1; u32 b14 : 4; u32 slot : 4; u32 b22 : 3; u32 b25 : 1; u32 b26 : 1; u32 hi : 5; u8 pad[0x2C]; } Entry;
extern Entry D_8004E050[];
extern Slot D_8004E354[];
extern s8 D_8005B06C[];
extern s8 D_8009A790[];
void *sys_alloc_memory(s32);
void sys_free_memory(void *);
u8 *text_get_string(s32);
s32 strcmp(s32 *, s32 *);
u8 save_load_named_profile(s8 *, Slot *, s32, s32, s32 (*)(void *));
u8 save_load_file_window(s8 *, s32, Slot *, s32, s32, s32, s32 (*)(void *), u8 *);
s32 save_get_card_slot(void);
void save_encode_profile_filename(s32, s8 *);
void save_assign_profile_slot(s32, s32);
void save_reset_player_profile(s32);
s32 save_is_profile_file_valid(void *);
s32 menu_get_active_pad(void);

static inline u8 *load(s32 n) {
    Slot *p;
    s32 c;
    u8 r;

    __builtin_memcpy(D_8009A790, D_8005B06C, 13);
    save_encode_profile_filename(n, D_8009A790 + 12);
    p = sys_alloc_memory(0x6CC);
    if (p != NULL) {
        c = menu_get_active_pad();
        if (n == 0) {
            r = save_load_file_window(D_8009A790, -1, p, 0, 0x64C, c, save_is_profile_file_valid, text_get_string(0x10C));
        } else {
            r = save_load_named_profile(D_8009A790, p, 0, n, save_is_profile_file_valid);
        }
        if (r) {
            p->bits.b28 = save_get_card_slot();
        } else {
            sys_free_memory(p);
            p = NULL;
        }
    }
    return p;
}

static inline s32 find(Slot *s) {
    s32 found = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (strcmp(&D_8004E354[i].name, &s->name) == 0
            && D_8004E354[i].bits.b16 == s->bits.b16
            && D_8004E354[i].bits.b8 == s->bits.b8
            && D_8004E354[i].bits.b0 == s->bits.b0
            && D_8004E354[i].bits.b12 == s->bits.b12
            && D_8004E354[i].bits.b22 == s->bits.b22) {
            found = i;
            break;
        }
    }
    return found;
}

static inline s32 find2(u8 *t) {
    Slot *s = (Slot *)t;
    s32 found = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (strcmp(&D_8004E354[i].name, &s->name) == 0
            && D_8004E354[i].bits.b16 == s->bits.b16
            && D_8004E354[i].bits.b8 == s->bits.b8
            && D_8004E354[i].bits.b0 == s->bits.b0
            && D_8004E354[i].bits.b12 == s->bits.b12
            && D_8004E354[i].bits.b22 == s->bits.b22) {
            found = i;
            break;
        }
    }
    return found;
}

static inline s32 find3(u8 *t) {
    Slot *s = (Slot *)t;
    s32 found = -1;
    s32 i;

    s->opt.d = 0;
    for (i = 0; i < 4; i++) {
        if (strcmp(&D_8004E354[i].name, &s->name) == 0
            && D_8004E354[i].bits.b16 == s->bits.b16
            && D_8004E354[i].bits.b8 == s->bits.b8
            && D_8004E354[i].bits.b0 == s->bits.b0
            && D_8004E354[i].bits.b12 == s->bits.b12
            && D_8004E354[i].bits.b22 == s->bits.b22) {
            found = i;
            break;
        }
    }
    return found;
}

static inline s32 find4(Slot *s) {
    s32 found = -1;
    s32 i;

    s->opt.d = 0;
    for (i = 0; i < 4; i++) {
        if (strcmp(&D_8004E354[i].name, &s->name) == 0
            && D_8004E354[i].bits.b16 == s->bits.b16
            && D_8004E354[i].bits.b8 == s->bits.b8
            && D_8004E354[i].bits.b0 == s->bits.b0
            && D_8004E354[i].bits.b12 == s->bits.b12
            && D_8004E354[i].bits.b22 == s->bits.b22) {
            found = i;
            break;
        }
    }
    return found;
}

u8 save_load_profile_for_driver(s32 arg0, s32 arg1) {
    u8 ret = 0;
    s32 k;
    u8 *s = load(arg1);

    if (s != NULL) {
        Slot *q = (Slot *)s;
        q->opt.d = 0;
        k = find(q);
        if (k != -1) {
            D_8004E050[arg0].slot = k;
        } else {
            D_8004E050[arg0].slot = 15;
            save_assign_profile_slot(arg0, -1);
            save_reset_player_profile(arg0);
        }
        __builtin_memcpy(&D_8004E354[D_8004E050[arg0].slot], s, 0x64C);
        D_8004E354[D_8004E050[arg0].slot].x1A = 0;
        D_8004E354[D_8004E050[arg0].slot].x19 = 0;
        D_8004E354[D_8004E050[arg0].slot].x18 = 0;
        D_8004E050[arg0].a = D_8004E354[D_8004E050[arg0].slot].opt.a;
        D_8004E050[arg0].b25 = D_8004E354[D_8004E050[arg0].slot].opt.c;
        D_8004E050[arg0].b13 = 1;
        D_8004E050[arg0].b26 = 0;
        sys_free_memory(s);
        ret = 1;
    }
    return ret;
}
