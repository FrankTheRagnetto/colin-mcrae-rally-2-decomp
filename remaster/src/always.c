/* always.c — in memory from the first menu on (ALWAYS in tools/disco.py, brought by menu_start in resident.c): saving on its own,
 * and the drivers' real names wherever the game writes their three letters.
 *
 * Saving: the game says "this changed" (D_8004925D the settings file, D_8004E350 a driver's file); saver() runs once a
 * picture and writes, a piece at a time, with the console's own memory card library working in the background: the
 * race never stops and nobody is asked anything. A write that fails is tried again.
 * Before it writes the settings file it reads the one on the card and keeps the best of the two: a saved moment of the
 * emulator taken up again has the records of its day in memory, and must not put them over the newer ones. */
#include "drivers.h"
#include "skins.h"
typedef void Draw(s32 font, const void *text, s32 x, s32 y, const void *colour, s32 align);     /* whole numbers: less code */
s32 func_80042830(s32 card, const void *file, s32 mode);             /* open */
void func_800429B8(void);                                            /* close */
void func_80042C64(const void *from, u16 at, s32 size);              /* write */
void func_800429FC(void *to, s32 at, s32 size);                      /* read */
void func_80019B4C(void *to, const void *from, s32 size);
s32 func_80043138(s32 no_wait, s32 *what, s32 *result);              /* is it done? */
s32 func_8003EC68(s32 card);                                         /* look at the card again */
s32 func_8003EDB4(const void *file, s32 card, void *data, s32 at, s32 size, const void *title);
extern volatile s32 D_8005A8CC;              /* what the memory card library is doing */
extern s32 D_8005A8E0;                       /* its open file, or -1 */
#define SETTINGS_FILE 4

typedef struct { u8 *from; u16 at, size; } Part;
static u32 last[32];                         /* the table's last 128 bytes, without the day */
static const Part settings[4] = {
    { (u8 *)0x801FF500, 0x1600, 0x980 }, { (u8 *)last, 0x1F80, 0x80 }, { (u8 *)0x801FF400, CARD_NAMES, 0x100 }, { (u8 *)0x8004C64C, 0x200, 0x1400 },
};
#define CARD 0x801FD000                      /* 0xA00 bytes, just before this program: what is read from the card */
#define READS 4
static const Part reads[READS] = { { (u8 *)CARD, 0x1600, 0xA00 }, { (u8 *)CARD, 0x200, 0xA00 }, { (u8 *)CARD, 0xB80, 0x780 }, { (u8 *)CARD, CARD_NAMES, 0x100 } };
static s8 job = -1;                          /* 0-3 a driver, 4 the settings, -1 nothing */
static u8 step;
static s16 pause;

static u8 *changed(s32 i) { return i == SETTINGS_FILE ? &D_8004925D : &D_8004E350[i]; }

/* the game's mark of a whole file: the same words every time, so a file caught half written is still good */
static void seal(u32 *p, u32 *end) {
    if (!p[0]) { p[0] = 0xAA000151; p[1] = 0x69000151; }
    end[0] = ~p[0]; end[1] = ~p[1];
}

#define BLOCK 0x8004C64C
#define STAGES 0x728                         /* in the block: the rally stages' records, 8 x 11, and at 0x9E8 their split times */
typedef struct { u8 name[4]; u32 what : 7, time : 16, rest : 9; } StageRec;
static void take(void) {                     /* the piece just read: whatever is better there comes into memory */
    static u8 better[88];
    s32 i, k;
    if (step == 0) {
        CarRecs *c = (CarRecs *)CARD;
        k = today(c->today);                 /* put there by whoever started the game: the day, never in the sum */
        if (k) RECS->today = k;
        c->today = 0;
        if (c->magic != MAGIC || c->sum != records_sum(c)) return;
        for (i = 0; i < TRACKS; i++) for (k = 0; k < CARS; k++) offer(i, k, c->r[i][k].time, c->r[i][k].name, c->r[i][k].automatic, c->day[i][k]);
        for (i = 0; i < DRIVERS; i++) if (c->laps[i].name[0]) for (k = 0; k < DRIVERS; k++) {
            u16 *a = c->laps[i].car, *b = RECS->laps[k].car;
            if (!RECS->laps[k].name[0]) func_80019B4C(&RECS->laps[k], &c->laps[i], sizeof(Laps));
            else if (!key_same(RECS->laps[k].name, c->laps[i].name)) continue;
            for (k = 0; k < CARS + TRACKS; k++) if (a[k] > b[k]) b[k] = a[k];
            break;
        }
    } else if (step == 1) {
        StageRec *c = (StageRec *)(CARD + STAGES), *m = (StageRec *)(BLOCK + STAGES);
        u32 *a = (u32 *)(CARD + 0xCC), *b = (u32 *)(BLOCK + 0xCC);
        s32 good = *(u32 *)CARD == 0x426C15B2;
        for (i = 0; i < 88; i++, c++, m++) { better[i] = good && c->time < m->time; if (better[i]) *m = *c; }
        if (good) for (i = 0; i < 2; i++) if (a[i] > b[i]) b[i] = a[i];        /* what has been unlocked only grows */
    } else if (step == 2) {
        for (i = 0; i < 88; i++) if (better[i]) func_80019B4C((void *)(BLOCK + 0x9E8 + 20 * i), (void *)(CARD + 0x9E8 - 0x980 + 20 * i), 20);
    } else {
        Names *c = (Names *)CARD;
        if (c->sum == names_sum(c)) for (i = 0; i < NAMED; i++) if (c->n[i].key[0] && !name_find(c->n[i].key)) name_set(c->n[i].key, c->n[i].name);
    }
}

static void ready(void) {                    /* all is in memory: the marks of a good file */
    u32 *p = (u32 *)BLOCK, now = RECS->today;
    s32 k;
    p[0] = 0x426C15B2; p[1] = 0x13A8;
    seal(p + 2, p + 0x13A0 / 4);
    rec_sync();
    RECS->today = 0;
    RECS->magic = MAGIC;
    RECS->sum = records_sum(RECS);
    for (k = 0; k < 32; k++) last[k] = ((u32 *)RECS)[0x980 / 4 + k];
    RECS->today = now;
    NAMES->sum = names_sum(NAMES);
}

static void next(void) {                     /* the piece of this step: read, or written */
    if (job == SETTINGS_FILE) {
        const Part *p = step < READS ? &reads[step] : &settings[step - READS];
        if (step == READS) ready();
        if (step < READS) func_800429FC(p->from, p->at, p->size);
        else func_80042C64(p->from, p->at, p->size);
    } else func_80042C64(&D_8004E354[job], 0x200, 0x680);
}

static void stop(s32 bad) {
    func_800429B8();
    if (bad) { *changed(job) = 1; pause = 120; }
    job = -1;
}

static void start(s32 i) {
    static const u8 file[] = "BASLUS-01222-SETTING";
    u32 *p = i == SETTINGS_FILE ? (u32 *)0x8004C64C : (u32 *)&D_8004E354[i];
    const u8 *name = i == SETTINGS_FILE ? file : driver_file[i];
    s32 r, from = 0;
    *changed(i) = 0;
    if (i == SETTINGS_FILE) {
        ready();
    } else {
        if (!D_8004E354[i].name[0] || p[5] >> 21 & 1 || !name[0]) return;       /* nobody, or a guest of the knock-out */
        p[2] = 0x3E692D05; p[3] = 0x64C;
        p[5] &= ~(3 << 28);
        if (!p[0x644 / 4]) { p[0x644 / 4] = 0xAA000151; p[0x648 / 4] = 0x69000151; }
        p[0] = ~p[0x644 / 4]; p[1] = ~p[0x648 / 4];
    }
    r = func_80042830(0, name, 1);
    if (r == 5) {                            /* a new file */
        func_8003EDB4(name, 0, p, 0, i == SETTINGS_FILE ? 0x13A8 : 0x64C, i == SETTINGS_FILE ? (const u8 *)"CMR2 Settings" : (const u8 *)"CMR2 Driver");
        r = func_80042830(0, name, 1);
        from = READS;                        /* nothing to keep */
    }
    if (r) { func_8003EC68(0); *changed(i) = 1; pause = 300; return; }
    job = i; step = from;
    next();
}

static void go_on(s32 no_wait) {
    s32 r = 0, done = func_80043138(no_wait, 0, &r);
    if (!done) return;
    if (done < 0 || r) { stop(1); return; }
    if (job == SETTINGS_FILE) {
        if (step < READS) take();
        if (++step < READS + 4) { next(); return; }
    }
    stop(0);
}

/* Options and records, all the time: whatever changes there is saved, whoever changed it (the game marks an arcade
 * lap or an unlock, not an option nor a rally stage's record). 64 words a picture, a round every third of a second.
 * Left out: what the menus are choosing now (mode, cheats of this race) and the time spent racing. */
static void watch(void) {
    static u32 seen, run;
    static s32 at;
    u32 *p = (u32 *)0x8004C64C;
    s32 i;
    if (!at) { at = 9; run = p[6] ^ p[7] << 1 ^ (p[5] & 0x40007) ^ p[8] << 16; }
    for (i = 0; i < 64; i++) {
        run = (run << 5 | run >> 27) ^ p[at];
        if (++at < 0x139C / 4) continue;
        if (seen && seen != run) D_8004925D = 1;
        seen = run;
        at = 0;
        break;
    }
}

void saver(void) {
    s32 i;
    watch();
    if (job >= 0) { go_on(1); return; }
    if (pause) { pause--; return; }
    if (D_8005A8CC || D_8005A8E0 >= 0) return;       /* the game is using the card */
    for (i = SETTINGS_FILE; i >= 0; i--) if (*changed(i)) { start(i); return; }
}

void flush(void) { while (job >= 0) go_on(0); }

/* ---- records ---- */
u8 rec_new[4];

extern const s32 D_80049160[CARS];           /* car -> base model: how it drives */
s32 same_car(s32 a, s32 b) { return a == b || (D_80049160[a] == D_80049160[b] && a != PANDA && b != PANDA); }

CarRec *rec_best(s32 track, s32 car) {
    CarRec *r = RECS->r[track], *b = &r[car];
    s32 i;
    for (i = 0; i < CARS; i++) if (r[i].time && same_car(i, car) && (!b->time || r[i].time < b->time)) b = &r[i];
    return b;
}

s32 skin_of(const u8 *key) {
    Name *n = name_find(key);
    return n && RECS->yellow[n - NAMES->n] == 1;
}
void skin_set(const u8 *key, s32 yellow) {
    Name *n = name_find(key);
    if (n) { RECS->yellow[n - NAMES->n] = yellow; D_8004925D = 1; }
}

s32 offer(s32 track, u32 car, u32 time, const u8 *name, s32 automatic, u32 day) {
    CarRec *r, *b;
    if (car >= CARS || time == 0 || time >= NO_TIME) return 0;
    r = &RECS->r[track][car];
    if (r->time && r->time <= time) return 0;
    b = rec_best(track, car);
    car = !b->time || time < b->time;        /* a record of the car, whatever its colour */
    r->time = time;
    r->automatic = automatic;
    (&RECS->day[0][0])[r - &RECS->r[0][0]] = day;
    r->name[0] = name[0]; r->name[1] = name[1]; r->name[2] = name[2];
    return car;
}

/* What the game itself remembers (its one record a track, every loaded driver's own best) is also a car's record. */
void rec_sync(void) {
    s32 t, d;
    GameRec *g = func_8001CB90()->lap;
    for (t = 0; t < TRACKS; t++) {
        offer(t, g[t].car, g[t].time, g[t].name, g[t].automatic, 0);
        for (d = 0; d < 4; d++) {
            OwnRec *o = &D_8004E354[d].book.lap[t];
            if (o->set) offer(t, o->car, o->time, D_8004E354[d].name, o->automatic, 0);
        }
    }
}

/* the race's box: a driver's name at x, or as much before it as a wide name needs to end clear of the time at `end` */
s32 func_80019CAC(s32 font, const void *text);
extern const Col D_800D7214;
void named(const u8 *name, s32 x, s32 y, s32 end) {
    end -= func_80019CAC(0, name) + 4;
    ((Draw *)func_80019DF0)(0, name, end < x ? end : x, y, &D_800D7214, 0x21);
}
/* the page of the times: "player : name" is the name alone when it would reach the times beside it */
static const u8 *no_label(const u8 *text) {
    const u8 *label = func_80034044(0x9B), *t = text;
    while (*label == *t && *t) { label++; t++; }
    return *label == '%' && func_80019CAC(1, text) > D_80049A00->w * 140 / 640 ? t : text;
}

/* Every text of the pause and result pages passes here instead of the game's routine. The small line under a
 * larger one goes lower (it touched its letters) and has a soft shadow; the larger ones have none: it filled the gaps
 * between their letters with black. A place number stands in the middle of its little box. */
void placed(s32 font, const void *text, s32 x, s32 y, const Col *colour, s32 align) {
    static const Col shadow = { 0x10, 0x10, 0x28, 0xFF };
    Draw *draw = (Draw *)func_80019DF0;
    text = no_label(text);
    if (!font) {
        y += 3;
        draw(font, text, x + 1, y + 1, &shadow, align);
    } else if (align == 0x12) y += 2;
    draw(font, text, x, y, colour, align);
}

/* ---- names ---- */
s32 key_same(const u8 *a, const u8 *b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; }

Name *name_find(const u8 *key) {
    Name *n = NAMES->n;
    s32 i;
    if (key[0]) for (i = 0; i < NAMED; i++, n++) if (key_same(n->key, key)) return n;
    return 0;
}

/* a name for these three letters: at most LONGEST, cut between two words if it can be */
void name_set(const u8 *key, const u8 *name) {
    Name *n = name_find(key);
    s32 i, cut = 0;
    if (!n) for (n = NAMES->n; n->key[0]; n++) if (n == &NAMES->n[NAMED - 1]) return;
    for (i = 0; i < 3; i++) n->key[i] = key[i];
    if (!name[0]) name = key;
    for (i = 0; i < LONGEST && name[i]; i++) { n->name[i] = name[i]; if (name[i] == ' ' && i) cut = i; }
    n->name[i == LONGEST && name[i] && cut ? cut : i] = 0;
}

/* Is this text three letters of a driver, kept by the game where it keeps names (drivers, records, the name it copies
 * on its stack for a heading)? Then the real name. Any other text of the game is left alone, whatever it says: a new
 * name while it is typed too ("mar" is not yet the "maria" there already is). */
static const u8 *real(const u8 *t) {
    u32 a = (u32)t;
    Name *n;
    if (a - 0x8004C720 >= 0x12D4 && a != 0x8004E364 && a != 0x8004E9B0 && a != 0x8004EFFC && a != 0x8004F648 && a >> 10 != 0x1F800000 >> 10 && a != 0x800D71C0 && a != 0x800D71C4 && a != 0x800E14A0) return t;
    if (t[3]) return t;
    n = name_find(t);
    return n ? n->name : t;
}
const u8 *real_text(const u8 *t) { return real(t); }

u8 *real_copy(u8 *to, const u8 *from) {      /* the game's strcpy */
    u32 a = (u32)to;
    u8 *p = to;
    if (!to || !from) return to;
    if (a == 0x80054B6C || a == 0x8009ACF8) from = real(from);       /* only on its way to the screen */
    while ((*p++ = *from++)) ;
    return to;
}

/* The game's own routines for texts start with a jump to these (menu_start): the text goes through real(), then the
 * two instructions the jump took the place of, then back. */
__asm__(
    ".set noreorder\n.set noat\n"
    ".macro through name, reg\n"
    ".globl \\name\n\\name:\n"
    "addiu $sp, $sp, -40\n sw $ra, 32($sp)\n sw $a0, 16($sp)\n sw $a1, 20($sp)\n sw $a2, 24($sp)\n sw $a3, 28($sp)\n"
    "jal real_text\n move $a0, \\reg\n"
    "lw $ra, 32($sp)\n lw $a0, 16($sp)\n lw $a1, 20($sp)\n lw $a2, 24($sp)\n lw $a3, 28($sp)\n addiu $sp, $sp, 40\n"
    "move \\reg, $v0\n"
    ".endm\n"
    "through hook_text, $a1\n .word 0x8fb80010, 0x8fb90014\n j func_80019DF8\n nop\n"
    "through hook_width, $a1\n .word 0x24080018, 0x00880018\n j func_80019CB4\n nop\n"
    /* putting together: only on its way to the screen (the shared buffer); a name the game keeps stays three letters, its room is
     * no larger (the best driver of the session: a long one wrote over the clock's counters after it) */
    ".globl hook_print\nhook_print:\n lui $t8, 0x8005\n addiu $t8, $t8, 0x4B6C\n subu $t8, $a0, $t8\n sltiu $t8, $t8, 0x100\n beqz $t8, 1f\n nop\n"
    "through hook_print1, $a1\n through hook_print2, $a2\n through hook_print3, $a3\n 1: .word 0xafa50004, 0xafa60008\n j func_800264A8\n nop\n"
    ".set reorder\n.set at\n");

/* The music comes from the disc and every file read stops it: the page of the cars reads one at every car. When asked,
 * it starts again from where it was: two and a half sectors a picture; its eight tunes are woven 32 sectors at a time. */
s32 VSync(s32); void func_8003A030(s32 sector, u8 *at);
static s32 two(u8 bcd) { return (bcd >> 4) * 10 + (bcd & 15); }
u32 music_goes_on;                           /* 0, or the picture it was stopped at */
void music_start(File *f) {                  /* its file has just been found */
    static u32 since;
    u32 now = VSync(-1), gone = (music_goes_on - since) * 5 / 2 & ~31;
    since = now;
    if (music_goes_on && gone < (u32)f->size >> 11) {
        func_8003A030((two(f->at[0]) * 60 + two(f->at[1])) * 75 + two(f->at[2]) - 150 + gone, f->at);
        since -= gone * 2 / 5;
    }
    music_goes_on = 0;
}
