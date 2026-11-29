#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif
s32 func_8026FCC4(M2C_UNK32,f32,M2C_UNK32,M2C_UNK32,f32,M2C_UNK32,f32);
s32 func_802753F0(); s32 func_802776D8(s32,void *);
extern s32 D_212078; extern void *D_8006A4FC; extern f32 D_80075568[16],D_8007AFC0[3],D_8007AFD0[3]; extern void *D_8007AFF8; extern f32 D_8007B0A4;
s32 func_80274F0C(s32 arg0,f32 arg1) {
 void *p8007AFF8;
 f32 x,y; s32 i;
 if((*(s16*)((s8 *)D_8007AFF8 + 0x20))==-1 && (*(s8*)((s8 *)D_8007AFF8 + 0x4f))<2) {
  if(arg1==0.0f) {
   p8007AFF8 = D_8007AFF8;
   (*(s8*)((s8 *)p8007AFF8 + 0x4f))=0;
   p8007AFF8 = D_8007AFF8;
   (*(f32*)((s8 *)p8007AFF8 + 0x70))=D_80075568[9];
   do {
       p8007AFF8 = D_8007AFF8;
       (*(f32*)((s8 *)p8007AFF8 + 0x74))=D_80075568[10];
   } while (0);
   p8007AFF8 = D_8007AFF8;
   (*(s32*)((s8 *)p8007AFF8 + 0x44))|=0x40;
   (*(s8*)((s8 *)D_8007AFF8 + 0x3c))=2;
   (*(f32*)((s8 *)D_8007AFF8 + 0x78))=D_80075568[11];
   func_802776D8(arg0&255,D_8007AFF8); func_802753F0(); return 1;
  }
  p8007AFF8 = D_8007AFF8; x=(*(f32*)((s8 *)p8007AFF8 + 0x6c)); y=*(f32*)0x214240; D_8007B0A4=x;
  if(x!=y){(*(f32*)((s8 *)p8007AFF8 + 0x6c))=y; (*(s32*)((s8 *)p8007AFF8 + 0x44))&=~0x400;}
  D_8007AFD0[0]=D_80075568[9]; D_8007AFD0[2]=D_80075568[11]; D_8007AFD0[1]= (*(f32*)0x214244) + (D_80075568[10]);
  D_8007AFC0[0]=(*(f32*)((s8 *)D_8006A4FC + 0x24));
  D_8007AFC0[1]=(*(f32*)((s8 *)D_8006A4FC + 0x28))+(*(f32*)((s8 *)((*(u8*)((s8 *)p8007AFF8 + 0x40))*0x6c+D_212078) + 0x30))+*(f32*)0x214248;
  D_8007AFC0[2]=(*(f32*)((s8 *)D_8006A4FC + 0x2c));
  func_8026FCC4((s32)D_8007AFC0[0],D_8007AFC0[1],(s32)D_8007AFC0[2],(s32)D_8007AFD0[0],D_8007AFD0[1],(s32)D_8007AFD0[2],*(f32*)0x21424c);
 }
 return 0;
}
