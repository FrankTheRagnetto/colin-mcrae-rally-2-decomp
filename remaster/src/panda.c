/* panda.c — how the Panda drives. It lives inside GAME/8008C50C (a car's figures, at the loading and at every restart),
 * in the place of its list of figures written number by number (8008C88C-8008CE50): the same figures are a table here,
 * and what is left over is our room. Only car 14 is touched: every other car, replay and ghost drives as before. */
#include "game.h"
#define PANDA 14
#define ENGINE 0x75C2                        /* the 205's */
#define WEIGHT 0x2FC0000
#define GRAB 0x2000                          /* how much of the sideways speed goes at every step (30 a second) */
#define MOST 0x1000                          /* and at most this much: 0xA3D = 1 m/s */
#define CALM 0x2000                          /* how much of the turning the tyres gave it goes at every step: only the steering turns it */
typedef long long s64;
typedef struct { s32 x, y, z; } Vec;
typedef struct {
    u8 p0[0x1B5], handbrake, p1[0x1CC - 0x1B6]; s32 size[3];
    u8 p2[0x31C - 0x1D8]; Vec ahead, up, side; u8 p3[0x3C4 - 0x340]; Vec going;      /* going: 1 = 25 m/s */
    u8 p9[0x3E0 - 0x3D0]; s32 turning; u8 p4[0x718 - 0x3E4]; s32 shape[5], speed; u8 p5[0x73C - 0x730];
    s32 engine, engine_now, p744, revs; u8 p6[0xABA - 0x74C]; s8 slot;
    u8 p7[0xAD4 - 0xABB]; s8 down; u8 p8[0xB19 - 0xAD5], rolling;                        /* down: how many wheels are on the ground */
} Car;
extern Car *D_800DB1CC;
extern s32 D_800DB050[];                     /* which car of the list is in each place */
extern u8 D_800D6E8C;
extern s32 D_800D6E90, D_800D6E94;
s32 func_80015140(s32, s32);                 /* a x b */
s32 func_800166F8(const Vec *, const Vec *); /* how much of one is along the other */
void func_80016640(Vec *, const Vec *, s32); /* a vector x a number */
u8 func_80021280(void);                      /* a race against computer cars */
u8 func_80021120(void);                      /* players on the screen */
void func_800CA400(Car *, s32);
void *func_80047524(void);                   /* the next piece of the car's file */
void func_80047508(void);
void func_80028448(s32);
void func_80036570(void *picture, s32);
void func_80036708(s32, s32, s32);
extern s32 driver;                           /* src/who.c */
s32 skin_of(const u8 *key);                  /* 1 = the yellow one */


/* by base model (table D_80049160): size x3, weight and engine in one, how the body sits and leans (the 7th is two in one) */
static const s32 models[13][8] = {
    { 0x426E9, 0x16B85, 0x1C51E, 0x3E8570A, 0x1CCCC, 0x8000, 0xCF5C3D70, 0x10CCC },
    { 0x4451E, 0x15999, 0x1D70A, 0x400570A, 0x1CCCC, 0xF851, 0xCF5C570A, 0x1147A },
    { 0x40F5C, 0x163D7, 0x1C51E, 0x3E85687, 0x1CCCC, 0x451E, 0xCF5C4CCC, 0x1147A },
    { 0x44560, 0x15EB8, 0x1CFDF, 0x3E8570A, 0x1CCCC, 0x14CCC, 0xB0A34CCC, 0xFA9F },
    { 0x40312, 0x14CCC, 0x1C51E, 0x3E8570A, 0x1C000, 0xCCCC, 0xE3D74CCC, 0x12DD2 },
    { 0x41C28, 0x154BC, 0x1D47A, 0x3E85C28, 0x1C000, 0x10000, 0xE3D74CCC, 0x12DD2 },
    { 0x3E3D7, 0x15EB8, 0x1C28F, 0x3A663D7, 0x1AE14, 0x9C28, 0xCF5C4CCC, 0xFAE1 },
    { 0x475C2, 0x1570A, 0x1C28F, 0x3C74A3D, 0x1E147, 0x1028F, 0xCF5C4CCC, 0xFAE1 },
    { 0x30083, 0x14041, 0x18000, 0x1BF3AE1, 0x13333, 0x4CCC, 0xB5C22666, 0xFA9F },
    { 0x3B958, 0x15DB2, 0x1E041, 0x3456666, 0x1A666, 0x9999, 0xE3D74CCC, 0xE106 },
    { 0x3B333, 0x106A7, 0x1CF5C, 0x2DC570A, 0x1A666, 0x13333, 0xCA3D4CCC, 0xE106 },
    { 0x3D333, 0x15999, 0x1C312, 0x2FC75C2, 0x1A666, 0x9999, 0xE3D74CCC, 0xE106 },
    { 0x3EC49, 0x146A7, 0x1C28F, 0x34E570A, 0x1A666, 0x13333, 0xCA3D4CCC, 0xE106 },
};
#define LIMIT(kind) ((kind) == 7 || (kind) == 8 ? 0x88B02 : 0x98B02)          /* the engine's highest speed */

static s32 computer(s32 slot) { return slot && func_80021280() && func_80021120() == 1; }     /* the game's own test */
static s32 panda(const Car *c) { return D_800DB050[c->slot] == PANDA; }

/* -> the weight; in the high half, 1 = pulls with four wheels whatever the set-up says */
s64 figures(u32 kind) {
    Car *c = D_800DB1CC;
    const s32 *m = models[kind];
    s32 i, weight = m[3] & 0xFFFF0000, engine = m[3] & 0xFFFF, revs, four = 0;
    for (i = 0; i < 3; i++) c->size[i] = m[i];
    c->shape[0] = m[4];
    c->shape[1] = m[5];
    c->shape[2] = m[6] & 0xFFFF;
    c->shape[3] = m[7];
    c->shape[4] = (u32)m[6] >> 16;
    if (panda(c)) {                          /* the engine and the weight of the 205, on four wheels */
        engine = ENGINE; weight = WEIGHT; four = 1;
        kind = 11;
    }
    revs = LIMIT(kind);
    if (computer(c->slot) && kind - 6 < 6 && kind != 8) {     /* the game's own levelling: 6, 7, 9, 10, 11 */
        engine = 0x570A; weight = 0x3E80000; revs = 0x98B02; four = 1;
    }
    c->engine = engine;
    c->revs = revs;
    return (s64)four << 32 | (u32)weight;
}

/* Its tyres, at every step. The game's own sum gives a wheel that slips forward almost nothing sideways, however good the
 * tyre (GAME/80085328: only the ratio of the two slips counts), so more grip does not hold a car with this engine: here
 * the car itself is brought back to where its nose points, and the turning the front tyres then give it alone is calmed
 * (without that it spins off the road; that alone, without the first, makes it slide more). Free with the handbrake, with a wheel in the air, rolling. */
static void push(Car *c, const Vec *way, s32 much) {
    Vec v;
    s32 i;
    func_80016640(&v, way, much);
    for (i = 0; i < 3; i++) (&c->going.x)[i] += (&v.x)[i];
}
void tyres(Car *c, s32 wet) {
    s32 lost;
    func_800CA400(c, wet);
    if (!panda(c) || computer(c->slot) || c->handbrake | c->rolling || c->down != 4) return;
    lost = func_80015140(func_800166F8(&c->going, &c->side), GRAB);
    if ((u32)(lost + MOST) > 2 * MOST) lost = lost < 0 ? -MOST : MOST;
    c->turning -= func_80015140(c->turning, CALM);
    push(c, &c->side, -lost);
}

/* The second paint: piece 11 of the car's file, only the colours, over the first one just loaded; the heaviest file has
 * the race's own after it (12). */
void painted(s32 slot) {
    void *colours = func_80047524(), *race = func_80047524();
    if (race) colours = race;
    if (D_800DB050[slot] == PANDA && colours && skin_of(func_8001E2B4(driver))) {
        if (D_800D6E8C) func_80036708(1, D_800D6E90 << 6, D_800D6E94 << 8);
        func_80036570(colours, 0x400);
        func_80028448(0);
    }
    func_80047508();
}
