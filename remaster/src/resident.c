/* resident.c — always in memory, in the room of a drawing routine the game never calls (SLUS/80010998, 0x7A4 bytes):
 * what must be there before the menus bring always.c. The table lives in RECS and on the memory card inside the game's
 * own settings file, in the part of its 8 KB the game never uses (+0x1400 of its data; the game's part ends at
 * +0x13A8). An older save has old rubbish there: the mark tells it apart, and the table starts empty, then rec_sync()
 * fills in what the save does know. */
#include "drivers.h"
#define GAME_PART 0x1400                     /* 0x13A8 rounded up as the game does */
#define HEAD 0x200

void func_8001C5A8(void *);                  /* the game's starting records */
void func_800429FC(void *to, s32 at, s32 size);       /* memory card: read, */
void func_80043138(s32, s32, s32 *result);            /* wait for the end */
u8 *func_8008CF40(void);                     /* start of the menu program: gives the first free address */
void func_80019B00(void *at, s32 value, s32 size);
void func_80019B4C(void *to, const void *from, s32 size);
void EnterCriticalSection(void); void FlushCache(void); void ExitCriticalSection(void);

u8 driver_file[4][24];
u8 always_on;

u32 records_sum(const CarRecs *c) {
    const u16 *p = (const u16 *)c->r;
    u32 s = MAGIC;
    s32 i;
    for (i = 0; i < (s32)(sizeof(CarRecs) - 8) / 2; i++) s = (s << 5 | s >> 27) ^ p[i];
    return s;
}

static void empty(void) {
    u32 *p = (u32 *)RECS;
    s32 i;
    for (i = 0; i < (s32)sizeof(CarRecs) / 4; i++) p[i] = 0;
}

static s32 is_key(const u8 *n) {
    s32 i;
    for (i = 0; i < 3; i++) if (n[i] && n[i] != ' ' && n[i] != '.' && (u8)(n[i] - 'a') > 25) return 0;
    return n[0] != 0;
}
/* The mark is ours but the sum is not: the card was copied or switched off while a lap was being written. Every
 * record is whole on its own, old or new: only what cannot be a record goes. */
static void mend(void) {
    CarRec *r = RECS->r[0];
    s32 i;
    for (i = 0; i < TRACKS * CARS; i++, r++) if (r->time >= NO_TIME || !is_key(r->name)) r->time = 0;
    for (i = 0; i < DRIVERS; i++) if (!is_key(RECS->laps[i].name)) RECS->laps[i].name[0] = 0;
}

u32 names_sum(const Names *n) {
    const u8 *p = (const u8 *)n->n;
    u32 s = 0x4E414D45, i;
    for (i = 0; i < sizeof(Names) - 4; i++) s = (s << 5 | s >> 27) ^ p[i];
    return s;
}

/* Where the game says how much working memory there is. The order just after the call (8001B29C) keeps the number F500, which nobody
 * uses any more: it is how whoever starts the game (our own player does) knows this disc and gives it the day.
 * It was the real end of memory once; when that moved, no lap had a date any more. */
void func_80027408(void *from, u32 end);
void memory(void *from) { func_80027408(from, 0x801FD000); }

u32 today(u32 t) { return (t & 0xFFFF) + (t >> 16) == 0xFFFF ? t : 0; }

void rec_defaults(void *records) { empty(); func_80019B00(NAMES, 0, sizeof(Names)); func_8001C5A8(records); }

void rec_read(void *to, s32 at, s32 size) {
    s32 result;
    if (size == GAME_PART && at == HEAD) {
        u32 was = RECS->today, now;
        func_800429FC(RECS, HEAD + GAME_PART, sizeof(CarRecs));
        func_80043138(0, 0, &result);
        now = today(RECS->today);
        RECS->today = 0;
        if (result || RECS->magic != MAGIC) empty();
        else if (RECS->sum != records_sum(RECS)) mend();
        RECS->today = now ? now : was;
        func_800429FC(NAMES, CARD_NAMES, sizeof(Names));
        func_80043138(0, 0, &result);
        if (result || NAMES->sum != names_sum(NAMES)) func_80019B00(NAMES, 0, sizeof(Names));
    }
    func_800429FC(to, at, size);
}

/* The menus: their program throws its pictures away once they are in picture memory; our pages (src/pages.c) travel
 * at the end of its file and move to the first address that becomes free. */
extern u8 pages_from[], pages_size[], more_size[], always_at[], always_size[], hook_text[], hook_width[], hook_print[], real_copy[];
#define JUMP(from, to) (*(u32 *)(from) = 2 << 26 | ((u32)(to) & 0xFFFFFFF) >> 2, ((u32 *)(from))[1] = 0)
u8 *menu_start(void) {
    u8 *free = func_8008CF40();
    if (always_on) flush();
    else if (RECS->magic != MAGIC) {         /* no table was read from the card: the opening films left their rubbish there */
        u32 now = today(RECS->today);
        empty();
        func_80019B00(NAMES, 0, sizeof(Names));
        RECS->today = now;
    }
    func_80019B4C(always_at, pages_from + (s32)pages_size + (s32)more_size, (s32)always_size);     /* first: the others may land on it */
    func_80019B4C(free, pages_from, (s32)pages_size + (s32)more_size);       /* the pages, and the packed cars that found no room */
    JUMP(0x80019DF0, hook_text);             /* writing a text, */
    JUMP(0x80019CAC, hook_width);            /* measuring it, */
    JUMP(0x800264A0, hook_print);            /* putting it together */
    JUMP(0x800342C0, real_copy);             /* and copying it: see real() */
    always_on = 1;
    EnterCriticalSection(); FlushCache(); ExitCriticalSection();
    return free + (s32)pages_size + (s32)more_size;
}

void func_8001BB18(void);
void picture(void) {                         /* once a picture, in every program */
    func_8001BB18();
    if (always_on) saver();
}
void card_free(s32 a, s32 *b, s32 *c) {      /* the game wants the card for itself */
    if (always_on) flush();
    ((void (*)(s32, s32 *, s32 *))func_80043138)(a, b, c);
}
