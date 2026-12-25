/* gfx_track_wheel_contacts - For the first car only: notes where each wheel touches the ground, on which surface and how far it moved since last time, so that skid marks and dust can be drawn there. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u8 p0[0x2A4];
    V3 pos;
    u8 p1[0xCC];
    V3 w[4];
    u8 p2[0x344];
    void *m;
    u8 p3[0x346];
    s16 h[4];
    u8 p4[0x8];
    s16 surf[4];
    u8 p5[0xB2];
    u8 on[4];
} Car;
extern Car *D_800DE5D0[];
extern V3 D_800DEC38[][4];
extern V3 D_800DEC70[][4];
extern u8 D_800DECA0[][4];
extern V3 D_800DECA4[][4];
extern V3 D_800DECD4[][4];
extern s32 D_800DED04[];
extern u8 D_800DED08[][4];
extern s32 D_800DED0C[][4];
extern u8 D_800DED1C[][4];
extern u8 D_800DED20[][4];
extern u8 D_800DED24[][4];
extern s32 D_800DED28[][4];
void math_rotate_vector(V3 *, V3 *, void *);
s32 math_vector_length(V3 *);
s32 trk_get_ground_shade(s16);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void gfx_track_wheel_contacts(s32 arg0) {
    V3 d;
    s32 i;
    Car *car;

    if (arg0 <= 0) {
        car = D_800DE5D0[arg0];
        D_800DED04[arg0] = 0;
        for (i = 0; i < 4; i++) {
            if (D_800DECA0[arg0][i]) {
                D_800DECD4[arg0][i].x = D_800DECA4[arg0][i].x;
                D_800DECD4[arg0][i].y = D_800DECA4[arg0][i].y;
                D_800DECD4[arg0][i].z = D_800DECA4[arg0][i].z;
                D_800DECA0[arg0][i] = 0;
            } else {
                d.x = D_800DECD4[arg0][i].x - D_800DECA4[arg0][i].x;
                d.y = D_800DECD4[arg0][i].y - D_800DECA4[arg0][i].y;
                d.z = D_800DECD4[arg0][i].z - D_800DECA4[arg0][i].z;
                d.y = 0;
                if (ABS(math_vector_length(&d)) > 0x14CCC) {
                    D_800DECD4[arg0][i].x = D_800DECA4[arg0][i].x;
                    D_800DECD4[arg0][i].y = D_800DECA4[arg0][i].y;
                    D_800DECD4[arg0][i].z = D_800DECA4[arg0][i].z;
                    D_800DEC38[arg0][i].x = 0;
                    D_800DEC38[arg0][i].y = 0;
                    D_800DEC38[arg0][i].z = 0;
                    D_800DECA0[arg0][i] = 1;
                } else if (ABS(math_vector_length(&d)) >= 0x199A) {
                    D_800DECD4[arg0][i].x = D_800DECA4[arg0][i].x;
                    D_800DECD4[arg0][i].y = D_800DECA4[arg0][i].y;
                    D_800DECD4[arg0][i].z = D_800DECA4[arg0][i].z;
                    D_800DEC38[arg0][i].x = d.x;
                    D_800DEC38[arg0][i].y = d.y;
                    D_800DEC38[arg0][i].z = d.z;
                }
            }
            D_800DED08[arg0][i] = car->on[i];
            D_800DED1C[arg0][i] = D_800DED20[arg0][i];
            D_800DED28[arg0][i] = car->surf[i];
            if (car->on[i] == 1) {
                D_800DED0C[arg0][i]++;
                D_800DED04[arg0]++;
            } else {
                D_800DED0C[arg0][i] = 0;
            }
            d = car->w[i];
            d.y -= 0x5999;
            math_rotate_vector(&D_800DEC70[arg0][i], &d, car->m);
            D_800DECA4[arg0][i].x = D_800DEC70[arg0][i].x + car->pos.x;
            D_800DECA4[arg0][i].y = D_800DEC70[arg0][i].y + car->pos.y;
            D_800DECA4[arg0][i].z = D_800DEC70[arg0][i].z + car->pos.z;
            D_800DED24[arg0][i] = ~((trk_get_ground_shade(car->h[i]) * 255 >> 16) / 2);
        }
    }
}
