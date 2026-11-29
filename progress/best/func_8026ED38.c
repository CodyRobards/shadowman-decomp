s32 func_801043F8();
s32 func_80104C50();
s32 func_80104DE0();
s32 func_8023646C();
s16 func_8023648C();
f32 func_80236544();
extern s32 D_800312B4[];
void func_8026ED38(s32 arg0, s16 arg1) {
 s32 p; s32 n; s32 i; s32 id;
  s32 key;
 s32 k; s32 t; u8 *r;
 if (arg0 == 0) return;
 if (arg1 == -1) return;
 p=func_80104C50(arg0, arg1);
 n=func_8023646C(p)&0xff;
 i=func_801043F8((n*7)*8,2,0);
 if (n != 0) key = p;
 do {
   r = (u8 *)(i + 0x34);
   id=func_8023646C(key)&0xff;
   if(id) {
     k = id - 1;
     *(s32 *)(r-0x2c)=D_800312B4[k];
   }
   *(f32 *)(r-0x28)=func_80236544(key);
   *(f32 *)(r-0x24)=func_80236544(key);
   *(f32 *)(r-0x20)=func_80236544(key);
   *(f32 *)(r-0x1c)=func_80236544(key);
   *(f32 *)(r-0x18)=func_80236544(key);
   *(f32 *)(r-0x14)=func_80236544(key);
   *(f32 *)(r-0x10)=func_80236544(key);
   *(s16 *)(r-0x8)=func_8023648C(key);
   *(s16 *)(r-0x6)=func_8023648C(key);
   *(s16 *)(r-0x4)=func_8023648C(key);
   *(s16 *)(r+0x0)=func_8023648C(key);
   i+=0x38;
   t = n;
   n = n - 1;
 } while (t != 0);
 func_80104DE0(p);
}
