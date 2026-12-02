typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V;
s32 func_8026FB28();
void func_8026FCC4(V, V, f32);
s32 func_80273800();
s32 func_802776D8(s32);
typedef struct 
{
  u8 p[0x44];
  u32 flags;
  u8 p1[0x28];
  u8 b6C[4];
  u8 p2[0x70 - 0x70];
  V a;
  V b;
} BadT;
extern BadT *D_8007AFF8;
extern V D_80075568;
extern V *D_8006A4FC;
extern f32 D_8007B0A4;
extern V D_8007AFC0;
extern V D_8007AFD0;
extern u8 D_212078[];
s32 func_8026F9B4(s32 arg0)
{
  u8 *__base_D_212078;
  f32 x;
  f32 y;
  if (!(func_80273800() & 0xFFFF))
  {
    return func_8026FB28();
  }
  x = *((f32 *) 0x213F0C); y = *((f32 *) (((u8 *) D_8007AFF8) + 0x6C)); D_8007B0A4 = y;
  if (y != x)
  {
    *((f32 *) (((u8 *) D_8007AFF8) + 0x6C)) = x;
    *((s32 *) (((u8 *) D_8007AFF8) + 0x44)) &= ~0x400;
  }
  if (D_8007B0A4 != 0.0f)
  {
    D_8007AFD0.x = D_80075568.x; D_8007AFD0.z = D_80075568.z; D_8007AFD0.y = D_80075568.y + (*((f32 *) 0x213F10));
    D_8007AFC0.x = D_8006A4FC->x;
    __base_D_212078 = D_212078;
    D_8007AFC0.y = (D_8006A4FC->y + (*((f32 *) ((__base_D_212078 + 0x30) + ((*((u8 *) (((u8 *) D_8007AFF8) + 0x40))) * 0x6C))))) + (*((f32 *) 0x213F14));
    D_8007AFC0.z = D_8006A4FC->z;
    func_8026FCC4(D_8007AFC0, D_8007AFD0, *((f32 *) 0x213F18));
  }
  else
  {
 do { *((f32 *) (((u8 *) D_8007AFF8) + 0x74)) = D_80075568.y; *((f32 *) (((u8 *) D_8007AFF8) + 0x70)) = D_80075568.x; } while (0);
    *((f32 *) (((u8 *) D_8007AFF8) + 0x78)) = D_80075568.z;
    func_802776D8(arg0 & 255);
  }
  return 1;
}
