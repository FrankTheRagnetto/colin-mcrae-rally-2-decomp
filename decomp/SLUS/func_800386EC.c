/* func_800386EC -  (a best reading, not sure) */
typedef int s32; typedef unsigned char u8; typedef short s16;
typedef struct { u8 pad[0xF0]; } T;
typedef struct { u8 pad[0xA]; s16 a; } W;
extern s32 D_80049F54;
extern s32 D_80049F58;
extern s32 D_80049F68;
extern s32 D_80049F6C[];
extern W *D_80049FBC;
extern T D_8005948C[];
void _dirFailAuto(T *, s32);
void func_800387E0(T *);
s32 _padInitSioMode(T *);

s32 func_800386EC(s32 arg0) {
    s32 r;
    T *base = D_8005948C;
    s32 skip = -9;

    do {
        T *t = (T *)(D_80049F54 * sizeof(T) + (s32)base);
        if (arg0 != skip) {
            if (arg0 == 0) {
                D_80049F6C[D_80049F54] = 0;
            } else {
                _dirFailAuto(t, arg0);
                func_800387E0(t);
            }
        }
        D_80049F58 = 0;
        D_80049FBC->a = 0;
        D_80049F54++;
        if (D_80049F68 >= D_80049F54) {
            r = _padInitSioMode((T *)(D_80049F54 * sizeof(T) + (s32)base));
        } else {
            r = 1;
        }
        arg0 = 0xFFFF;
    } while (r == 0);
    return r;
}
