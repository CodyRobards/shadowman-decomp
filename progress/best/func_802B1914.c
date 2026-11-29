#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 func_8025DD7C();
s32 func_80296738();
s32 func_802968C0();
s32 func_802A5D00();
f32 func_802A65D0(void *, f32, f32);
extern s32 D_8002C824;
void func_802B1914(void *arg0)
{
  f32 z = 0.0f;
  char sp10[0x18];
  f32 sp28[7];
  s32 sp44;
  s32 sp74[3];
  s8 sp80;
  volatile s32 sp90;
  volatile unsigned int temp;
  temp = func_80296738(D_8002C824); sp90 = temp;
  if (temp)
  {
    sp28[3] = *((s32 *) (((char *) arg0) + 0x54)); sp28[4] = *((s32 *) (((char *) arg0) + 0x58)); sp28[5] = *((s32 *) (((char *) arg0) + 0x5c));
    sp74[0] = func_802968C0(0x1e); sp28[0] = z; sp28[2] = z; sp74[2] = 0; sp74[1] = 0; sp80 = 0xff;
    sp28[1] = *((f32 *) 0x216980); sp28[6] = func_802A65D0(arg0, 1.0f, 0.95f);
    func_802A5D00(((char *) arg0) + 0x6c, &sp44);
    func_8025DD7C(sp10, 2, 6, -1);
  }
}

