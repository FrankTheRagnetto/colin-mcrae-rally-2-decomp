/* MemCardSync - Sony library function (LIBMCRD). */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
extern s32 D_8005A8BC;
extern s32 D_8005A8C0;
extern s32 D_8005A8CC[];
s32 MemCardSync(s32 arg0, s32 *arg1, s32 *arg2)
{
  volatile s32 *r;
  s32 x;
  s32 y;
  if (((volatile s32 *) D_8005A8CC)[0] || ((volatile s32 *) D_8005A8CC)[2])
  {
    x = ((volatile s32 *) D_8005A8CC)[0];
    y = ((volatile s32 *) D_8005A8CC)[1];
    if (arg0 == 0)
    {
      if (((volatile s32 *) D_8005A8CC)[2] == 0)
      {
 do { r = (volatile s32 *) D_8005A8CC; } while (0);
        r += 2;
        do
        {
        }
        while ((*r) == 0);
      }
      r += 1;
      r -= 1;
      if (arg2 != 0)
      {
        volatile s32 *q = &D_8005A8C0;
        *arg2 = *q;
      }
      if (arg1 != 0)
      {
        volatile s32 *q = &D_8005A8BC;
        *arg1 = *q;
      }
      {
        volatile s32 *t;
        do
        {
          t = (volatile s32 *) D_8005A8CC;
        }
        while (0);
        t[2] = 0;
      }
      return 1;
    }
    if (((volatile s32 *) D_8005A8CC)[2] == 0)
    {
      if (arg2 != 0)
      {
        *arg2 = y;
      }
      if (arg1 != 0)
      {
        *arg1 = x;
      }
      return 0;
    }
    if (arg2 != 0)
    {
      volatile s32 *q = &D_8005A8C0;
      *arg2 = *q;
    }
    if (arg1 != 0)
    {
      volatile s32 *q = &D_8005A8BC;
      *arg1 = *q;
    }
    ((volatile s32 *) D_8005A8CC)[2] = 0;
    return 1;
  }
  return -1;
}
