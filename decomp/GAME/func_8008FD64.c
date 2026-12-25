/* snd_queue_pace_note_words - Turns one pace note into the words the co-driver says, in a fixed order, and swaps left and right when the mirror cheat is on. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { s32 id; s32 handle; u32 b0 : 1; u32 used : 1; u32 rest : 30; } Slot;
typedef struct { u32 a : 4; u32 b : 2; u32 c : 4; u32 d : 2; u32 e : 3; u32 f : 2; u32 g : 4; u32 h : 2; u32 k : 1; u32 m : 1; u32 n : 3; u32 l : 2; u32 o : 2; } Bits;
extern s32 D_800D6EE0;
extern Slot D_800DB2C0[];
u8 race_is_cheat_on(s32);

static inline void Add(s32 arg0) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (!D_800DB2C0[i].used) {
            D_800DB2C0[i].used = 1;
            D_800DB2C0[i].id = arg0;
            D_800DB2C0[i].b0 = 0;
            D_800DB2C0[i].handle = -1;
            i = 20;
        }
    }
}

void snd_queue_pace_note_words(Bits arg0) {
    s32 b = arg0.b;
    s32 c = arg0.c;
    s32 d = arg0.d;
    s32 e = arg0.e;
    s32 h = arg0.h;
    s32 k = arg0.k;
    s32 f = arg0.f;
    s32 g = arg0.g;
    s32 l = arg0.l;
    s32 m = arg0.m;
    s32 n = arg0.n;
    s32 a = arg0.a;

    if (a == 6 && b == 0 && c == 0 && d == 0 && e == 0 && g == 0 && h == 0 && f == 0 && l == 0 && m == 0 && n == 0) {
        return;
    }
    if (a == 9) {
        Add(D_800D6EE0 + 0x37);
    }
    switch (c) {
    case 1:
        Add(D_800D6EE0 + 14);
        break;
    case 2:
        Add(D_800D6EE0 + 15);
        break;
    case 3:
        Add(D_800D6EE0 + 16);
        break;
    case 4:
        Add(D_800D6EE0 + 17);
        break;
    case 5:
        Add(D_800D6EE0 + 18);
        break;
    case 6:
        Add(D_800D6EE0 + 19);
        break;
    case 7:
        Add(D_800D6EE0 + 20);
        break;
    case 8:
        Add(D_800D6EE0 + 21);
        break;
    case 9:
        Add(D_800D6EE0 + 22);
        break;
    case 10:
        Add(D_800D6EE0 + 22);
        break;
    case 11:
        Add(D_800D6EE0 + 22);
        break;
    case 12:
        Add(D_800D6EE0 + 22);
        break;
    case 13:
        Add(D_800D6EE0 + 22);
        break;
    case 14:
        Add(D_800D6EE0 + 22);
        break;
    }
    switch (h) {
    case 1:
        Add(D_800D6EE0 + 26);
        break;
    case 2:
        Add(D_800D6EE0 + 27);
        break;
    }
    switch (d) {
    case 1:
        Add(D_800D6EE0 + 10);
        break;
    case 2:
        Add(D_800D6EE0 + 28);
        break;
    }
    if (k == 1) {
        Add(D_800D6EE0 + 0x1D);
    }
    switch (a) {
    case 6:
        Add(D_800D6EE0 + 0);
        break;
    case 5:
        Add(D_800D6EE0 + 1);
        break;
    case 4:
        Add(D_800D6EE0 + 2);
        break;
    case 3:
        Add(D_800D6EE0 + 3);
        break;
    case 2:
        Add(D_800D6EE0 + 4);
        break;
    case 1:
        Add(D_800D6EE0 + 5);
        break;
    case 8:
        Add(D_800D6EE0 + 7);
        break;
    case 7:
        Add(D_800D6EE0 + 6);
        break;
    }
    switch (b) {
    case 1:
        if (race_is_cheat_on(2)) {
            Add(D_800D6EE0 + 9);
        } else {
            Add(D_800D6EE0 + 8);
        }
        break;
    case 2:
        if (race_is_cheat_on(2)) {
            Add(D_800D6EE0 + 8);
        } else {
            Add(D_800D6EE0 + 9);
        }
        break;
    }
    switch (e) {
    case 1:
        Add(D_800D6EE0 + 12);
        break;
    case 2:
        Add(D_800D6EE0 + 11);
        break;
    case 3:
        Add(D_800D6EE0 + 30);
        break;
    }
    switch (f) {
    case 1:
        Add(D_800D6EE0 + 23);
        break;
    case 2:
        Add(D_800D6EE0 + 31);
        break;
    }
    switch (g) {
    case 1:
        Add(D_800D6EE0 + 25);
        break;
    case 14:
        Add(D_800D6EE0 + 54);
        break;
    case 2:
        Add(D_800D6EE0 + 24);
        break;
    case 15:
        Add(D_800D6EE0 + 32);
        break;
    case 6:
        Add(D_800D6EE0 + 33);
        break;
    case 3:
        Add(D_800D6EE0 + 34);
        break;
    case 4:
        Add(D_800D6EE0 + 35);
        break;
    case 5:
        Add(D_800D6EE0 + 36);
        break;
    case 7:
        Add(D_800D6EE0 + 37);
        break;
    case 8:
        Add(D_800D6EE0 + 38);
        break;
    case 9:
        Add(D_800D6EE0 + 39);
        break;
    case 10:
        Add(D_800D6EE0 + 40);
        break;
    case 11:
        Add(D_800D6EE0 + 41);
        break;
    case 12:
        Add(D_800D6EE0 + 42);
        break;
    case 13:
        Add(D_800D6EE0 + 43);
        break;
    }
    switch (l) {
    case 1:
        Add(D_800D6EE0 + 44);
        break;
    case 2:
        Add(D_800D6EE0 + 45);
        break;
    }
    if (m == 1) {
        Add(D_800D6EE0 + 0x2E);
    }
    switch (n) {
    case 1:
        Add(D_800D6EE0 + 47);
        break;
    case 2:
        Add(D_800D6EE0 + 48);
        break;
    case 3:
        Add(D_800D6EE0 + 49);
        break;
    case 4:
        Add(D_800D6EE0 + 50);
        break;
    case 5:
        Add(D_800D6EE0 + 51);
        break;
    case 6:
        Add(D_800D6EE0 + 52);
        break;
    case 7:
        Add(D_800D6EE0 + 53);
        break;
    }
}
