/* ai_lean_rival_body - Leans a rival's body when it speeds up, brakes or corners, like a spring that settles back, up to about 5 degrees. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct {
    u8 pad0[0x3C4];
    Vec posA;          /* 0x3C4 */
    Vec posB;          /* 0x3D0 */
    u8 pad3DC[0x2D0];
    Vec vel;           /* 0x6AC */
    u8 pad6B8[0x38];
    s32 unk6F0;
    Mat *mat;          /* 0x6F4 */
    u8 pad6F8[0x26C];
    s32 unk964;
    u8 pad968[0x189];
    u8 unkAF1;
} Car;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;
extern Vec D_800DB168;
extern Vec D_800DB178;
extern Vec D_800DB188;
extern Vec D_800DB198;
extern Vec D_800DB1A8[3];
extern Car *D_800DB1CC;
void math_rotate_vector_inverse(Vec *, Vec *, s32);
s32 math_vector_length(Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_mul_fixed(s32, s32);
s32 func_80047868(s32, s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)

void ai_lean_rival_body(void) {
    s32 len;
    s16 r;
    s16 ang;
    s32 sa;
    s32 ca;
    s32 sb;
    s32 cb;

    D_800DB168.x = D_800DB1CC->posB.x - D_800DB1CC->posA.x;
    D_800DB168.y = D_800DB1CC->posB.y - D_800DB1CC->posA.y;
    D_800DB168.z = D_800DB1CC->posB.z - D_800DB1CC->posA.z;
    math_rotate_vector_inverse(&D_800DB178, &D_800DB168, D_800DB1CC->unk6F0);
    if (math_vector_length(&D_800DB178) == 0 || D_800DB1CC->unkAF1 != 0) {
        D_800DB178.x = 0;
        D_800DB178.y = 0;
        D_800DB178.z = 0;
    }
    math_scale_vector(&D_800DB178, &D_800DB178, D_800D6EC4);
    D_800DB178.z *= 2;
    len = math_vector_length(&D_800DB1CC->vel);
    if (len > 0) {
        s32 f = -math_mul_fixed(len, D_800DB1CC->unk964);
        math_divide_vector(&D_800DB188, &D_800DB1CC->vel, len);
        math_scale_vector(&D_800DB188, &D_800DB188, f);
    } else {
        D_800DB188.x = 0;
        D_800DB188.y = 0;
        D_800DB188.z = 0;
    }
    D_800DB198.x = D_800DB188.x + D_800DB178.x;
    D_800DB198.y = D_800DB188.y + D_800DB178.y;
    D_800DB198.z = D_800DB188.z + D_800DB178.z;
    math_scale_vector(&D_800DB198, &D_800DB198, math_mul_fixed(D_800D6EC0, 0x13333));
    D_800DB198.y = 0;
    len = math_vector_length(&D_800DB198);
    if (math_mul_fixed(0x312, D_800D6EC0) < len) {
        math_divide_vector(&D_800DB198, &D_800DB198, len);
        math_scale_vector(&D_800DB198, &D_800DB198, math_mul_fixed(0x312, D_800D6EC0));
    }
    D_800DB1CC->vel.x += D_800DB198.x;
    D_800DB1CC->vel.y += D_800DB198.y;
    D_800DB1CC->vel.z += D_800DB198.z;
    D_800DB178 = D_800DB1CC->vel;
    if (ABS(D_800DB178.x) > 0x170A) {
 if (D_800DB178.x > 0) D_800DB178.x = 0x170A; else D_800DB178.x = -0x170A;}
    if (ABS(D_800DB178.z) > 0x170A) {
 if (D_800DB178.z > 0) D_800DB178.z = 0x170A; else D_800DB178.z = -0x170A;}
    r = func_80047868(__builtin_abs(D_800DB178.z) >> 4, math_mul_fixed(0x10000, 0x10000) >> 4);
    ang = r; if (D_800DB178.z < 0) ang = -ang;
    sa = SIN(ang);
    ca = COS(ang);
    r = func_80047868(__builtin_abs(D_800DB178.x) >> 4, math_mul_fixed(0x10000, 0x10000) >> 4);
    ang = r; if (D_800DB178.x < 0) ang = -ang;
    sb = SIN(ang);
    cb = COS(ang);
    (D_800DB1A8 + 0)->x = cb;
    (D_800DB1A8 + 0)->y = -sb;
    (D_800DB1A8 + 0)->z = 0;
    (D_800DB1A8 + 1)->x = math_mul_fixed(ca, sb);
    (D_800DB1A8 + 1)->y = math_mul_fixed(ca, cb);
    (D_800DB1A8 + 1)->z = sa;
    (D_800DB1A8 + 2)->x = math_mul_fixed(-sa, sb);
    (D_800DB1A8 + 2)->y = math_mul_fixed(-sa, cb);
    (D_800DB1A8 + 2)->z = ca;
    D_800DB1CC->mat->r[0].x = (D_800DB1A8 + 0)->x;
    D_800DB1CC->mat->r[1].x = (D_800DB1A8 + 0)->y;
    D_800DB1CC->mat->r[2].x = (D_800DB1A8 + 0)->z;
    D_800DB1CC->mat->r[0].y = (D_800DB1A8 + 1)->x;
    D_800DB1CC->mat->r[1].y = (D_800DB1A8 + 1)->y;
    D_800DB1CC->mat->r[2].y = (D_800DB1A8 + 1)->z;
    D_800DB1CC->mat->r[0].z = (D_800DB1A8 + 2)->x;
    D_800DB1CC->mat->r[1].z = (D_800DB1A8 + 2)->y;
    D_800DB1CC->mat->r[2].z = (D_800DB1A8 + 2)->z;
}
