#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8 *)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
void *func_802A5EC4();
extern u32 D_8007BD44;
typedef struct { u8 pad_0[0x10]; void * f10; u8 pad_14[0x24]; f32 f38; u8 pad_3C[0xC]; u8 f48; u8 f49; u8 f4A; u8 pad_4B[0x3]; s16 f4E; u8 f50; u8 pad_51[0x3]; u32 f54; u32 f58; u32 f5C; } PtrRec_temp_v0;
void *func_802AAD2C(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    u32 __repair_store_0;
    u32 __repair_store_1;
    u32 __repair_store_2;
 f32 temp_fv1; void *temp_v0;
 if ((u32)D_8007BD44>=5U) return NULL;
 temp_v0=func_802A5EC4(arg1,arg3,arg4,0,0);
 if(temp_v0!=NULL) {
  ((PtrRec_temp_v0 *) temp_v0)->f4E=0; ((PtrRec_temp_v0 *) temp_v0)->f10=arg2;
  if(arg2!=NULL) {
   __repair_store_0 = M2C_FIELD(arg2,u32 *,0x24);
   __repair_store_1 = M2C_FIELD(arg2,u32 *,0x28);
   __repair_store_2 = M2C_FIELD(arg2,u32 *,0x2C);
   M2C_FIELD(temp_v0, u32 *, 0x60) = __repair_store_0;
   M2C_FIELD(temp_v0, u32 *, 0x64) = __repair_store_1;
   M2C_FIELD(temp_v0, u32 *, 0x68) = __repair_store_2;
  } else {
   M2C_FIELD(temp_v0,u32 *,0x60)=((PtrRec_temp_v0 *) temp_v0)->f54;
   M2C_FIELD(temp_v0,u32 *,0x64)=((PtrRec_temp_v0 *) temp_v0)->f58;
   M2C_FIELD(temp_v0,u32 *,0x68)=((PtrRec_temp_v0 *) temp_v0)->f5C;
   temp_fv1=*(f32 *)0x2164E0;
   M2C_FIELD(temp_v0,f32 *,0x60)+=M2C_FIELD(arg1,f32 *,0)*(*(f32 *)0x2164E0);
   M2C_FIELD(temp_v0,f32 *,0x64)+=M2C_FIELD(arg1,f32 *,4)*(*(f32 *)0x2164E0);
   M2C_FIELD(temp_v0,f32 *,0x68)+=M2C_FIELD(arg1,f32 *,8)*(*(f32 *)0x2164E0);
  }
  ((PtrRec_temp_v0 *) temp_v0)->f48=0xFF; ((PtrRec_temp_v0 *) temp_v0)->f49=0xFF; ((PtrRec_temp_v0 *) temp_v0)->f4A=0xFF;
  ((PtrRec_temp_v0 *) temp_v0)->f50|=1;
  ((PtrRec_temp_v0 *) temp_v0)->f38=*(f32 *)(f32 *)0x2164E4;
  D_8007BD44+=1;
 }
 return temp_v0;
}
