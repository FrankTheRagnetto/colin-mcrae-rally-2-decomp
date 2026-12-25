/* replay_controls_unchanged - Checks whether the driver's controls are the same as in the last recorded entry, so the entry can just be made longer instead of writing a new one. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 a:2; u8 b:6; u8 c:2; u8 d:6; u8 e:6; u8 f:2; u8 g:7; u8 h:1; } Time;
typedef struct { u8 p0[0x1B0]; u8 f1B0[0xABA - 0x1B0]; s8 fABA; u8 p1[0xAFB - 0xABB]; u8 r, g, b; } Car;
s32 *pad_get_state(s32);
Car *car_get(u8);
s8 car_get_pad_port(s8);
void replay_pack_controls(void *, Time *, s32, u8, u8, u8);

static inline void get(Car *c, Time *o) { s32 kind, flag; kind = *pad_get_state(car_get_pad_port(c->fABA)); flag = 0;
 if (kind == 2 || kind == 4) flag = 1; replay_pack_controls(c->f1B0, o, flag, c->r, c->g, c->b); }
s32 replay_controls_unchanged(Time *arg0, u8 arg1) { Time t;  if (arg0->e == 0) return 1; if (arg0->e >= 0x3F) return 0; get(car_get(arg1), &t); if (arg0->b == t.b && arg0->d == t.d && arg0->g == t.g && arg0->c == t.c && arg0->f == t.f && arg0->a == t.a && arg0->h == t.h) return 1; return 0; }