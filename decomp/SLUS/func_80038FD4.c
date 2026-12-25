/* func_80038FD4 -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 b[9], x, a; } S;
extern S D_80049FF4;

void CdSyncCallback();
void func_80038FD4(void) { u8 *p = (u8 *)&D_80049FF4; s32 a = *(s32 *)p; p -= 0x28; CdSyncCallback(a); *(s32 *)(p + 0x24) = 0; 
}
