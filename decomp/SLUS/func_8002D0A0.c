/* gfx_turn_and_shift_node - Turns an object of the 3D scene around its own three axes and shifts it by a given amount. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[3][3]; V t; } M;
typedef struct Node { u8 pad0[0xC]; struct Node *next; u8 pad10[0x38]; s32 m[3][3]; V pos; u8 pad78[0x42]; u16 flags; } Node;
extern s16 D_80013140[];
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V *, V *, M *);
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);

#define ROTATE(m_, a_, ang) { \
    s = D_80013140[(ang) & 0xFFF] * 4; \
    c = D_80013140[((ang) + 0x400) & 0xFFF] * 4; \
    k = 0x10000 - c; \
    xx = math_mul_fixed((a_).x, (a_).x); \
    yy = math_mul_fixed((a_).y, (a_).y); \
    zz = math_mul_fixed((a_).z, (a_).z); \
    xy = math_mul_fixed(math_mul_fixed((a_).x, (a_).y), k); \
    xz = math_mul_fixed(math_mul_fixed((a_).x, (a_).z), k); \
    k = math_mul_fixed(math_mul_fixed((a_).z, (a_).y), k); \
    (m_).m[0][0] = xx + math_mul_fixed(c, 0x10000 - xx); \
    (m_).m[1][0] = xy - math_mul_fixed((a_).z, s); \
    (m_).m[2][0] = xz + math_mul_fixed((a_).y, s); \
    (m_).m[0][1] = xy + math_mul_fixed((a_).z, s); \
    (m_).m[1][1] = yy + math_mul_fixed(c, 0x10000 - yy); \
    (m_).m[2][1] = k - math_mul_fixed((a_).x, s); \
    (m_).m[0][2] = xz - math_mul_fixed((a_).y, s); \
    (m_).m[1][2] = k + math_mul_fixed((a_).x, s); \
    (m_).m[2][2] = zz + math_mul_fixed(c, 0x10000 - zz); \
    (m_).t.x = 0; \
    (m_).t.y = 0; \
    (m_).t.z = 0; \
}

void gfx_turn_and_shift_node(Node *arg0, V *arg1, s16 *arg2) {
    M m;
    V t;
    V ax[3];
    Node *p;
    s32 s, c, k, xx, yy, zz, xy, xz;

    ax[0].x = arg0->m[0][0];
    ax[0].y = arg0->m[1][0];
    ax[0].z = arg0->m[2][0];
    ax[1].x = arg0->m[0][1];
    ax[1].y = arg0->m[1][1];
    ax[1].z = arg0->m[2][1];
    ax[2].x = arg0->m[0][2];
    ax[2].y = arg0->m[1][2];
    ax[2].z = arg0->m[2][2];
    if (arg2[1] != 0) {
        ROTATE(m, ax[1], -arg2[1]);
        math_rotate_vector(&t, &ax[0], &m);
        math_divide_vector(&ax[0], &t, math_vector_length(&t));
        math_rotate_vector(&t, &ax[2], &m);
        math_divide_vector(&ax[2], &t, math_vector_length(&t));
    }
    if (arg2[2] != 0) {
        ROTATE(m, ax[2], -arg2[2]);
        math_rotate_vector(&t, &ax[0], &m);
        math_divide_vector(&ax[0], &t, math_vector_length(&t));
        math_rotate_vector(&t, &ax[1], &m);
        math_divide_vector(&ax[1], &t, math_vector_length(&t));
    }
    if (arg2[0] != 0) {
        ROTATE(m, ax[0], -arg2[0]);
        math_rotate_vector(&t, &ax[1], &m);
        math_divide_vector(&ax[1], &t, math_vector_length(&t));
        math_rotate_vector(&t, &ax[2], &m);
        math_divide_vector(&ax[2], &t, math_vector_length(&t));
    }
    arg0->m[0][0] = ax[0].x;
    arg0->m[1][0] = ax[0].y;
    arg0->m[2][0] = ax[0].z;
    arg0->m[0][1] = ax[1].x;
    arg0->m[1][1] = ax[1].y;
    arg0->m[2][1] = ax[1].z;
    arg0->m[0][2] = ax[2].x;
    arg0->m[1][2] = ax[2].y;
    arg0->m[2][2] = ax[2].z;
    arg0->pos.x += arg1->x;
    arg0->pos.y += arg1->y;
    arg0->pos.z += arg1->z;
    for (p = arg0; p != 0; p = p->next) {
        p->flags |= 1;
    }
}
