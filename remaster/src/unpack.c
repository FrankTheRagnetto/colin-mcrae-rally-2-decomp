/* unpack.c — the cars of the page of the cars live in memory, packed (tools/pagina.py): nothing is read from the disc
 * while cars are changed, so the music never stops. Unpacking one takes about a fifth of a second: it is a job on a stack
 * of its own, which hands the console back to the menu after so many screen lines and goes on at the next picture.
 * In FRONTEND, where the drawings of the cars were. inflate() is RFC 1951 without a header. */
#include "game.h"
#define LINES (*(volatile u16 *)0x1F801110)  /* the console counts the screen's lines here */
#define QUICK 9                              /* bits looked up in one go */

static u32 job_stack[1024], *job_sp, *menu_sp;
static void (*job)(void);
static u8 working;
static u16 began, given;
void swap(u32 **from, u32 **to);
__asm__(
    ".set noreorder\n.globl swap\nswap:\n addiu $sp, $sp, -48\n"
    " sw $s0, 0($sp)\n sw $s1, 4($sp)\n sw $s2, 8($sp)\n sw $s3, 12($sp)\n sw $s4, 16($sp)\n sw $s5, 20($sp)\n sw $s6, 24($sp)\n sw $s7, 28($sp)\n"
    " sw $fp, 32($sp)\n sw $ra, 36($sp)\n sw $sp, 0($a0)\n lw $sp, 0($a1)\n nop\n"
    " lw $s0, 0($sp)\n lw $s1, 4($sp)\n lw $s2, 8($sp)\n lw $s3, 12($sp)\n lw $s4, 16($sp)\n lw $s5, 20($sp)\n lw $s6, 24($sp)\n lw $s7, 28($sp)\n"
    " lw $fp, 32($sp)\n lw $ra, 36($sp)\n nop\n jr $ra\n addiu $sp, $sp, 48\n.set reorder\n");

static void pause(void) { swap(&job_sp, &menu_sp); }
void work_rest(void) { if ((u16)(LINES - began) >= given) pause(); }
static void run(void) {
    job();
    working = 0;
    for (;;) pause();
}
void work_start(void (*what)(void)) {        /* whatever was being done is dropped */
    job = what;
    job_sp = &job_stack[1024 - 24];
    job_sp[9] = (u32)run;
    working = 1;
}
void work_stop(void) { working = 0; }
s32 work_on(s32 lines) {                     /* -> 1 while there is still something to do */
    if (!working) return 0;
    began = LINES;
    given = lines;
    swap(&menu_sp, &job_sp);
    return working;
}

typedef struct { u16 quick[1 << QUICK], count[16], symbol[288]; } Codes;      /* quick: symbol << 4 | length, or 0 */
static Codes words, places;

static void codes(Codes *c, const u8 *length, s32 n) {
    u16 at[16];
    s32 i, k, code = 0, left;
    for (i = 0; i < 16; i++) c->count[i] = 0;
    for (i = 0; i < 1 << QUICK; i++) c->quick[i] = 0;
    for (i = 0; i < n; i++) c->count[length[i]]++;
    c->count[0] = 0;
    for (at[1] = 0, i = 1; i < 15; i++) at[i + 1] = at[i] + c->count[i];
    for (i = 0; i < n; i++) if (length[i]) c->symbol[at[length[i]]++] = i;
    for (k = 0, i = 1; i <= QUICK; i++, code <<= 1) for (left = c->count[i]; left; left--, code++, k++) {
        u32 turned = 0, b;
        for (b = 0; b < (u32)i; b++) turned |= (code >> b & 1) << (i - 1 - b);
        for (; turned < 1 << QUICK; turned += 1 << i) c->quick[turned] = c->symbol[k] << 4 | i;
    }
}

#define NEED(n) while (have < (n)) { bits |= (u32)*in++ << have; have += 8; }
#define DROP(n) (bits >>= (n), have -= (n))
#define TAKE(to, n) { NEED(n) to = bits & ((1 << (n)) - 1); DROP(n); }
#define SYMBOL(to, c) { \
    NEED(15) \
    to = (c).quick[bits & ((1 << QUICK) - 1)]; \
    if (to) { DROP(to & 15); to >>= 4; } \
    else { \
        s32 code = 0, first = 0, index = 0, l; \
        for (l = 1; l < 16; l++) { \
            s32 many = (c).count[l]; \
            code |= bits & 1; DROP(1); \
            if (code - many < first) { to = (c).symbol[index + (code - first)]; break; } \
            index += many; first = (first + many) << 1; code <<= 1; \
        } \
    } }

void inflate(const u8 *in, u8 *out) {
    static const u16 long_from[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
    static const u8 long_bits[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
    static const u16 back_from[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
    static const u8 order[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
    u8 length[320];
    u32 bits = 0;
    s32 have = 0, last, kind, n, fuel = 48;
    do {
        TAKE(last, 1)
        TAKE(kind, 2)
        s32 lits = 288, dists = 30, lens, i, s;
        if (kind == 1) {                     /* the codes everybody knows */
            for (i = 0; i < 288; i++) length[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
            for (; i < 318; i++) length[i] = 5;
        } else {                             /* its own (never a piece left as it was: tools/pagina.py) */
            TAKE(lits, 5) TAKE(dists, 5) TAKE(lens, 4)
            lits += 257; dists += 1; lens += 4;
            for (i = 0; i < 19; i++) length[order[i]] = 0;
            for (i = 0; i < lens; i++) TAKE(length[order[i]], 3)
            codes(&words, length, 19);
            for (i = 0; i < lits + dists;) {
                SYMBOL(s, words)
                if (s < 16) length[i++] = s;
                else {
                    s32 v = 0;
                    if (s == 16) { v = length[i - 1]; TAKE(n, 2) n += 3; }
                    else if (s == 17) { TAKE(n, 3) n += 3; }
                    else { TAKE(n, 7) n += 11; }
                    while (n--) length[i++] = v;
                }
            }
        }
        codes(&words, length, lits);
        codes(&places, length + lits, dists);
        for (;;) {
            if (!--fuel) { fuel = 48; work_rest(); }
            SYMBOL(s, words)
            if (s < 256) { *out++ = s; continue; }
            if (s == 256) break;
            s -= 257;
            TAKE(n, long_bits[s])
            n += long_from[s];
            SYMBOL(s, places)
            i = s < 4 ? 0 : (s >> 1) - 1;
            { s32 more; const u8 *was; TAKE(more, i) was = out - back_from[s] - more; while (n--) *out++ = *was++; }
        }
    } while (!last);
}
