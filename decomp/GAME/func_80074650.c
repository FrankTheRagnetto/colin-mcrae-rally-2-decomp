/* car_hit_wall_end - Handles a car running into the end of a wall: pushes it back out along the way it came and bounces it off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad0[0x244]; V box[8]; V pos; V prev; u8 pad2BC[0x60]; V x31C; u8 pad328[0x9C]; V vel; u8 pad3D0[0x6EA]; u8 xABA; } Car;
typedef struct { s32 w, l; s32 x8, xC; V ax; V ay; s32 x28; V pts[4]; } Box;
typedef struct { u8 pad0[0x1A]; u8 ang[2]; } Wall;
extern s16 D_80013140[];
extern s32 D_800D6CD0[];
extern V D_800DA54C;
extern V D_800DA55C;
extern V D_800DA56C;
extern V D_800DA57C;
extern V D_800DA58C;
extern V D_800DA59C;
extern V D_800DA5AC;
extern Car *D_800DA5B8;
extern Box *D_800DA5BC;
extern Wall *D_800DA5C0;
extern u8 D_800DA639;
extern s32 D_800DA63C;
extern V D_800DA64C;
extern V D_800DA65C;
extern V D_800DA66C;
extern s8 D_800DA678;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
void car_apply_hit(V *, V *, s32);
void car_build_collision_box(Box *, V *, V *, V *);
void car_start_push_chain(s32, s32, V *, s32);

#define ABS(a) ((a) < 0 ? -(a) : (a))

static inline s32 rad(s32 deg) {
    return math_mul_fixed(deg << 16, 0x1CCCC) / 360 >> 4;
}

#define HIT(p) { \
    D_800DA58C = *(p); \
    D_800DA58C.y = D_800DA5B8->pos.y; \
    car_apply_hit(&D_800DA56C, &D_800DA58C, 1); \
    len = math_vector_length(&D_800DA56C); \
    if (D_800DA639 == 0 || D_800DA63C < len) { \
        D_800DA639 = 1; \
        D_800DA63C = len; \
        D_800DA66C = D_800DA56C; \
        D_800DA678 = 2; \
        D_800DA64C = D_800DA58C; \
        D_800DA65C = D_800DA55C; \
    } \
}

static inline void add(V *a, V *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

s32 car_hit_wall_end(V *arg0, V *arg1, u8 arg2, s8 arg3) {
    s32 a, b, d1, d2, len, i;
    s32 t1 = 0, t2 = 0, side = -1;
    s32 best;
    u8 h1, h2;
    s16 ang;

    car_build_collision_box(D_800DA5BC, &D_800DA5B8->x31C, &D_800DA5B8->pos, D_800DA5B8->box);
    D_800DA54C.x = arg0->x - D_800DA5B8->pos.x;
    D_800DA54C.y = arg0->y - D_800DA5B8->pos.y;
    D_800DA54C.z = arg0->z - D_800DA5B8->pos.z;
    D_800DA54C.y = 0;
    a = math_dot_product(&D_800DA54C, &D_800DA5BC->ax);
    b = math_dot_product(&D_800DA54C, &D_800DA5BC->ay);
{ s32 lim = D_800DA5BC->w;
    if (a >= 0) {
        if (lim < a) {
            return 0;
        }
    } else if (lim < -a) {
        return 0;
    }
}
{ s32 lim = D_800DA5BC->l;
    if (b >= 0) {
        if (lim < b) {
            return 0;
        }
    } else if (lim < -b) {
        return 0;
    }
}
    D_800DA57C.x = arg0->x - D_800DA5B8->prev.x;
    D_800DA57C.y = arg0->y - D_800DA5B8->prev.y;
    D_800DA57C.z = arg0->z - D_800DA5B8->prev.z;
    D_800DA57C.y = 0;
    len = math_vector_length(&D_800DA57C);
    if (len > 0) {
    math_divide_vector(&D_800DA59C, &D_800DA57C, len);
    d1 = math_dot_product(&D_800DA59C, &D_800DA5BC->ax);
    d2 = math_dot_product(&D_800DA59C, &D_800DA5BC->ay);
    h1 = h2 = 0;
    best = 0x7D000000;
    if (d1 > 0x41) {
        t1 = math_div_fixed(D_800DA5BC->w - a, d1);
        h1 = 1;
    } else if (d1 < -0x41) {
        t1 = math_div_fixed(ABS(-D_800DA5BC->w - a), -d1);
        h1 = 1;
    }
    if (d2 > 0x41) {
        t2 = math_div_fixed(D_800DA5BC->l - b, d2);
        h2 = 1;
    } else if (d2 < -0x41) {
        t2 = math_div_fixed(ABS(-D_800DA5BC->l - b), -d2);
        h2 = 1;
    }
    if (h1 && t1 < best) {
        best = t1;
        side = 0;
    }
    if (h2 && t2 < best) {
        best = t2;
        side = 1;
    }
    math_scale_vector(&D_800DA59C, &D_800DA59C, -0x10000);
    math_scale_vector(&D_800DA5AC, &D_800DA59C, best);
    D_800DA5B8->pos.x += D_800DA5AC.x;
    D_800DA5B8->pos.y += D_800DA5AC.y;
    D_800DA5B8->pos.z += D_800DA5AC.z;
    for (i = 0; i < 8; i++) {
        V *q = (V *)((u8 *)D_800DA5B8 + i * 12 + 0x244); q->x += D_800DA5AC.x; q->y += D_800DA5AC.y; q->z += D_800DA5AC.z;
    }
    for (i = 0; i < 4; i++) {
        V *q = (V *)((u8 *)D_800DA5BC + i * 12 + 0x2C); q->x += D_800DA5AC.x; q->y += D_800DA5AC.y; q->z += D_800DA5AC.z;
    }
    car_start_push_chain(D_800DA5B8->xABA, -1, &D_800DA5AC, 0);
    len = arg2 != 0;
    if (D_800DA5C0->ang[len] != 0xFF) {
        ang = rad(D_800DA5C0->ang[len]);
        D_800DA55C.x = D_80013140[ang & 0xFFF] * 4;
        D_800DA55C.y = 0;
        D_800DA55C.z = D_80013140[(ang + 0x400) & 0xFFF] * 4;
        len = math_dot_product(&D_800DA5B8->vel, &D_800DA55C);
        if (len < 0) {
            math_scale_vector(&D_800DA56C, &D_800DA55C, -math_mul_fixed(len, D_800D6CD0[arg3] + 0x4CCC));
            HIT(arg0);
        }
    } else if (side != -1) {
        D_800DA55C.x = arg1->x - arg0->x;
        D_800DA55C.y = arg1->y - arg0->y;
        D_800DA55C.z = arg1->z - arg0->z;
        if (ABS(D_800DA55C.x) > ABS(D_800DA55C.y) && ABS(D_800DA55C.x) > ABS(D_800DA55C.z)) {
            math_divide_vector(&D_800DA55C, &D_800DA55C, ABS(D_800DA55C.x));
        } else if (ABS(D_800DA55C.y) > ABS(D_800DA55C.x) && ABS(D_800DA55C.y) > ABS(D_800DA55C.z)) {
            math_divide_vector(&D_800DA55C, &D_800DA55C, ABS(D_800DA55C.y));
        } else {
            math_divide_vector(&D_800DA55C, &D_800DA55C, ABS(D_800DA55C.z));
        }
        math_divide_vector(&D_800DA55C, &D_800DA55C, math_vector_length(&D_800DA55C));
        if (math_dot_product(&D_800DA55C, &D_800DA5B8->vel) > 0) {
            if (side == 0) {
                D_800DA55C = D_800DA5BC->ax;
            } else {
                D_800DA55C = D_800DA5BC->ay;
            }
            math_scale_vector(&D_800DA56C, &D_800DA55C, -math_mul_fixed(math_dot_product(&D_800DA5B8->vel, &D_800DA55C), D_800D6CD0[arg3] + 0x10000));
            HIT(arg0);
        }
    }
    return 1;
    }
    return 0;
}
