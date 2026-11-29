extern f32 D_80075568[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;
void func_8023B094(void *);
void func_80270E0C(void);
f32 func_8027A798(void);
f32 func_8026FCC4(f32,f32,f32,f32,f32,f32,f32);

f32 func_8027A6A0(void) {
 f32 v = *(f32 *)0x214478;
 f32 old = *(f32 *)((char *)D_8007AFF8 + 0x6c);
 if (old != v) {
  *(s32 *)((char *)D_8007AFF8 + 0x44) &= ~0x400;
  *(f32 *)((char *)D_8007AFF8 + 0x6c) = v;
  return (*(f32 *)((char *)D_8007AFF8 + 0x6c));
 } else {
  f32 *tbl = D_80075568;
  f32 save = *(f32 *)((char *)D_8006A4FC + 0x1c);
  func_80270E0C();
  func_8023B094(D_8006A4FC);
  func_8026FCC4(D_80075568[7], D_80075568[8], D_80075568[9], *(f32 *)((char *)D_8006A4FC + 0x24), *(f32 *)((char *)D_8006A4FC + 0x28), *(f32 *)((char *)D_8006A4FC + 0x2c), *(f32 *)0x214480);
  *(f32 *)((char *)D_8006A4FC + 0x1c) = save;
  func_8023B094(D_8006A4FC);
  return func_8027A798();
 }
}
