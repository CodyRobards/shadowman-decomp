/* machine draft */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK func_802C3220(M2C_UNK *, M2C_UNK *);
extern s16 D_80044EC6; extern f32 D_80045418; extern u16 D_8004541C; extern s32 D_800458B0; extern f32 D_80074BC0;
extern M2C_UNK D_80075518,D_80075568,D_8007BDB8,D_8007BED8;
typedef struct { u8 p[16]; f32 a; u8 q[16]; f32 x,y,z; } Rec;
typedef struct { unsigned char pad_0[46]; short field_2E; void * field_30; } __repair_record_p18;
void func_802C30D8(void) {
 M2C_UNK *p68;
 M2C_UNK *p18_1;
 M2C_UNK *p18_2;
 M2C_UNK *p18_3;
 f32 a,b,c;
 if(D_80044EC6 == 0) {
  p68=&D_80075568;
  if(((Rec*)p68)->a <= *(f32*)0x2183BC) {
   p18_1=&D_80075518;
   M2C_FIELD(((__repair_record_p18*)p18_1)->field_30,s32 *,0x410)=0;
   M2C_FIELD(((__repair_record_p18*)p18_1)->field_30,s32 *,0x40C)=0;
   func_8023DF7C(p68,p18_1,0x12,0xA,0x28,2);
  }
  if(D_8004541C != 0) {
   p18_2=&D_80075518;
   if(((__repair_record_p18*)p18_2)->field_2E>=0x29)
    func_802C3220(p68,p18_2);
  }
 } else {
  p18_3=&D_80075518;
  if(((__repair_record_p18*)p18_3)->field_2E<0x29 && D_80045418 <= *(f32*)0x2183C0) return;
  p68=&D_80075568;
  a=M2C_FIELD(&D_8007BDB8,f32 *,0)-((Rec*)p68)->x;
  b=M2C_FIELD(&D_8007BDB8,f32 *,4)-((Rec*)p68)->y;
  c=M2C_FIELD(&D_8007BDB8,f32 *,8)-((Rec*)p68)->z;
  if(a*a+b*b+c*c < D_80074BC0 * *(f32*)0x2183C4) {
   func_8023DF7C(p68,p18_3,0,0xA,0x28,2);
   D_800458B0=2;
   M2C_FIELD(&D_8007BED8,f32 *,0)=((Rec*)p68)->x;
   M2C_FIELD(&D_8007BED8,f32 *,4)=((Rec*)p68)->y;
   M2C_FIELD(&D_8007BED8,f32 *,8)=((Rec*)p68)->z;
  }
 }
}
