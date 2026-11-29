typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
extern s32 func_8027206C(s32,s32); extern void func_802744E8(void); extern void func_80274574(s32); extern void func_802745BC(void);
extern s32 func_802BA118(u8,s8); extern s32 func_802BA1A0(u8,s32); extern void *D_8007AFF8; extern s32 D_00214158[];
s32 func_802745C4(s32 arg0,s32 arg1,s32 arg2,s32 arg3) {
 s32 status=M2C_FIELD(D_8007AFF8,s8*,0x56),result; u32 i; void *p;
 if(status==0) {
  if(M2C_FIELD(D_8007AFF8,s8*,0x55)==1) {i=M2C_FIELD(D_8007AFF8,u8*,0x40)-2;if(i<0x36)return D_00214158[i];}
  if(arg0!=-1&&M2C_FIELD(M2C_FIELD(D_8007AFF8,M2C_UNK**,0x10C),s16*,4)!=arg0) {
   if(M2C_FIELD(D_8007AFF8,s32*,0x48)&0x10){func_8027206C(arg0,arg3);return -1;}
   func_8027206C(arg0,arg3);return 0;
  }
  if(func_802BA1A0(M2C_FIELD(D_8007AFF8,u8*,0x40),arg3)==3)func_802744E8(); return 0;
 }
 if (status>0)
 {
 if(status==1) {
  M2C_FIELD(D_8007AFF8,s32*,0x44)&=0xF7FFFFFF;
  if(arg1!=-1&&M2C_FIELD(M2C_FIELD(D_8007AFF8,M2C_UNK**,0x10C),s16*,4)!=arg1)func_8027206C(arg1,arg3); else func_80274574(arg1);
  return 1;
 }
 if(status==2) {
  M2C_FIELD(D_8007AFF8,s32*,0x44)&=0xF7FFFFFF;
  if(arg2!=-1&&M2C_FIELD(M2C_FIELD(D_8007AFF8,M2C_UNK**,0x10C),s16*,4)!=arg2){func_8027206C(arg2,arg3);p=(void*)0x80080000;} else {func_80274574(arg2);p=D_8007AFF8;}
  result=func_802BA118(M2C_FIELD(p,u8*,0x40),M2C_FIELD(p,s8*,0x56));
  if(result<5||result>=7)return 2;
  func_802745BC(); return 2;
 }
 return -1;
 }
 return -1;
}
