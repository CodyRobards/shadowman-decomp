s32 func_8023A0DC(f32, f32, s32, f32 *, void *);
s32 func_80270E0C(f32);
s32 func_80276EC0(f32, f32, s32, s32);
extern void *D_8006A4FC;
extern void *D_8007AFF8;

typedef struct { unsigned char pad_0[12]; float field_C; float field_10; int field_14; } __repair_record___repair_gptr0;
void func_802908C0(f32 arg0)
{
    void *__repair_gptr0;
  f32 a[3];
  s32 b;

  func_8023A0DC(0.0f, arg0, *(s32 *)&arg0, a, (char *)D_8006A4FC + 0x34);
    __repair_gptr0 = D_8006A4FC;
  ((__repair_record___repair_gptr0*)__repair_gptr0)->field_C = a[1];
  do { } while (0);
  b = *(s32 *)&a[2];
  ((__repair_record___repair_gptr0*)__repair_gptr0)->field_14 = b;
  func_80276EC0(arg0, ((__repair_record___repair_gptr0*)__repair_gptr0)->field_10, b, 0x10);
  if (*(u8 *)((char *)D_8007AFF8 + 0x39)) {
    func_80270E0C(*(f32 *)0x2156B0);
  }
}
