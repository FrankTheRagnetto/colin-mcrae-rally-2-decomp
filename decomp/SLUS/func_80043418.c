/* func_80043418 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 a, b, c; s32 p[14]; void (*fn)(s32, s32); s32 q[2]; volatile s32 n, m; } S;
typedef struct { s32 a, b; } R;
extern R D_8005A8BC;
extern S D_8005A8CC;
#define V(x) (*(volatile s32 *)&(x))
#define A(x) V(x)
#define B(x) V(x)
#define C(x) V(x)
#define F(x) V(x)
#define P (*s)
#define Q (*r)
s32 UserFuncComplete(void);
void UserFuncExecute(void);

void func_80043418(void) {
    void (*f)(s32, s32); void (*g)(s32, s32); S *s; R *r; 
    if (UserFuncComplete() == 0) {
        UserFuncExecute();
        if (UserFuncComplete() != 0) {
            s = &D_8005A8CC; do {} while (0); A(P.c) = 1; { s32 t = C(P.a); r = &D_8005A8BC; do {} while (0); B(Q.a) = t; }
            V(Q.b) = C(P.b);
            g = P.fn; V(P.a) = 0; do {} while (0); P.b = 0;
            if (g != NULL) g(F(Q.a), F(Q.b));
        }
    }
    D_8005A8CC.n = D_8005A8CC.n + 1; D_8005A8CC.m = D_8005A8CC.m + 1;
}

