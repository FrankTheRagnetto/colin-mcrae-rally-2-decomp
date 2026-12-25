/* menu_step_page - Runs one step of the open menu page: moves the cursor, changes values, runs the chosen line's action, plays the right sound, and tells which page comes next, if any. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
struct Menu;
typedef struct Item {
    s32 unk0;
    s8 unk4;
    s8 unk5;
    u8 f16 : 1;
    u8 f17 : 1;
    u8 f18 : 1;
    u8 f19 : 1;
    u8 f20 : 4;
    s8 type;
    s16 unk8;
    u8 max;
    u8 cur;
    s32 next;
    void (*fn)(struct Menu *, struct Item *);
} Item;
typedef struct {
    void (*move)(struct Menu *, Item *, s32);
    void (*change)(struct Menu *, Item *, s32);
    void (*enter)(struct Menu *, Item *, s32);
    void (*back)(struct Menu *, Item *, s32);
} Ops;
typedef struct Menu {
    s32 unk0;
    s16 unk4;
    s8 count;
    s8 cur;
    s32 back;
    union {
        u32 w;
        s8 b[4];
    } flags;
    Item items[21];
    void (*open)(struct Menu *, u8);
    void (*draw)(struct Menu *);
    s32 unk1BC;
    void (*close)(struct Menu *, u8);
    Ops *ops;
} Menu;
extern u8 D_8004BC80;
extern u8 D_8004BC81;
extern u32 D_8004BC84;
extern s32 D_8005AD5C;
extern u8 D_8005AD60;
extern u8 D_8005AD61;
extern u8 D_8005AD62;
extern s32 D_8005AD64;
extern s32 D_8005AD68;
extern s32 D_8005AD6C;
extern s32 D_8005AD70;
extern s32 D_8005AD74;
s32 snd_play_effect(s32, s32);
void snd_release_effect(s32);

#define SOUND(s) if (D_8004BC80 != 0 && (s) >= 0) { snd_release_effect(snd_play_effect((s), D_8005AD64)); }
#define CALL(f, v) if (m->ops != 0 && m->ops->f != 0) { m->ops->f(m, &m->items[m->cur], (v)); }

s32 menu_step_page(Menu *m, u32 pad) {
    Item *it;
    u8 ok;
    u8 back = 0;
    u8 dec;
    u8 inc;
    u8 prev;
    u8 next;
    u8 moved;
    s32 n;
    s32 ret;

    if (D_8004BC81 == 0 && (pad & 0x50) && (pad & 0xA0)) {
        pad = 0;
    }
    D_8004BC84 = pad;
    D_8005AD61 = 0;
    if (m == 0) {
        return 0;
    }
    if (D_8005AD60 != 0) {
        if (m->open != 0) {
            m->open(m, D_8005AD62);
        }
        D_8005AD60 = 0;
    }
    if (D_8005AD5C == 0) {
        if ((m->flags.w & 0x40000)) {
            ok = (pad >> 14) & 1;
        } else {
            ok = 0;
        }
        if ((m->flags.w & 0x80000)) {
            back = (pad >> 12) & 1;
        } else {
            back = 0;
        }
        if ((m->flags.w & 0x20000)) {
            if (m->flags.b[1] == 1) {
                dec = (pad >> 7) & 1;
                inc = (pad >> 5) & 1;
            } else {
                dec = (pad >> 4) & 1;
                inc = (pad >> 6) & 1;
            }
            if (dec && inc) {
                dec = 0;
            }
        } else {
            dec = 0;
            inc = 0;
        }
        if ((m->flags.w & 0x10000) && !dec && !inc) {
            if (m->flags.b[1] == 1) {
                prev = (pad >> 4) & 1;
                next = (pad >> 6) & 1;
            } else {
                prev = (pad >> 7) & 1;
                next = (pad >> 5) & 1;
            }
            if (prev && next) {
                prev = 0;
            }
        } else {
            prev = 0;
            next = 0;
        }
        n = m->count;
        while (n > 0 && !m->items[m->cur].f16) {
            m->cur++;
            n--;
            if (m->cur >= m->count) {
                m->cur = 0;
            }
        }
        if (prev) {
            u8 found;

            moved = 1;
            found = 1;
            if (m->cur > 0 || (m->flags.w & 0x100000)) {
                n = 0;
                do {
                    m->cur--;
                    if (m->cur < 0) {
                        m->cur += m->count;
                    }
                    n++;
                    if (n >= m->count) {
                        found = 0;
                    }
                } while (!m->items[m->cur].f16 || !m->items[m->cur].f17);
                m->flags.w |= 0x1000000;
                if (found) {
                    SOUND(D_8005AD74);
                }
            } else {
                moved = 0;
            }
            CALL(move, moved);
        } else if (next) {
            u8 found;

            moved = 1;
            found = 1;
            if (m->cur < m->count - 1 || ((m->flags.w & 0x100000) && m->count != 0)) {
                n = 0;
                do {
                    m->cur++;
                    if (m->cur >= m->count) {
                        m->cur = 0;
                    }
                    n++;
                    if (n >= m->count) {
                        found = 0;
                    }
                } while (!m->items[m->cur].f16 || !m->items[m->cur].f17);
                m->flags.w &= ~0x1000000;
                if (found) {
                    SOUND(D_8005AD74);
                }
            } else {
                moved = 0;
            }
            CALL(move, moved);
        }
        it = &m->items[m->cur];
        ok = ok && it->f16 != 0;
        if ((prev || next) && it->type == 6) {
            if ((m->flags.w >> 25) >= it->max) {
                m->flags.w = (m->flags.w & 0x1FFFFFF) | ((it->max - 1) << 25);
            }
            it->cur = (m->flags.w >> 25);
        }
        if (it->type == 3 || it->type == 6) {
            u8 chg;

            if (dec) {
                chg = 1;
                if (it->cur != 0 || it->f18 != 0) {
                    it->cur--;
                    if (it->cur == 0xFF) {
                        it->cur = it->max - 1;
                    }
                    SOUND(D_8005AD6C);
                } else {
                    chg = 0;
                }
                CALL(change, chg);
            } else if (inc || (ok && it->f19 != 0)) {
                chg = 1;
                if (it->cur < it->max - 1 || it->f18 != 0 || (ok && it->f19 != 0)) {
                    if (!ok || it->fn == 0) {
                        it->cur++;
                        if (it->cur >= it->max) {
                            it->cur = 0;
                        }
                    }
                    SOUND(D_8005AD6C);
                } else {
                    chg = 0;
                }
                CALL(change, chg);
            }
            m->flags.w = (m->flags.w & 0x1FFFFFF) | (it->cur << 25);
        }
        if (ok || back) {
            if (ok && it->fn != 0) {
                it->fn(m, it);
            }
            if (back || it->type == 1) {
                D_8005AD61 = 1;
                D_8005AD5C = m->back;
                CALL(back, 1);
                SOUND(D_8005AD70);
            } else if (it->type == 2) {
                D_8005AD5C = it->next;
                CALL(enter, 1);
                SOUND(D_8005AD68);
            }
        }
        if (m->draw != 0) {
            m->draw(m);
        }
    }
    if (D_8005AD5C != 0) {
        D_8005AD62 = back || m->items[m->cur].type == 1;
        if (m->close != 0) {
            m->close(m, D_8005AD62);
        }
        if (D_8005AD5C != 0) {
            D_8005AD60 = 1;
        }
    }
    ret = D_8005AD5C;
    D_8005AD5C = 0;
    return ret;
}
