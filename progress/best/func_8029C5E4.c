#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef struct { u8 pad[0x14]; f32 dt; } Timer;
extern Timer D_8007DB78;
extern s32 D_8002C1B0;
extern s32 D_8007BAB4;
s32 func_80296738();
s32 func_80297174(s32, f32);
void func_8021E990(f32,f32,s32*,u8,f32,f32,s32);
typedef struct { float field_0; float field_4; float field_8; unsigned char pad_C[12]; float field_18; float field_1C; float field_20; unsigned char pad_24[40]; float field_4C; float field_50; float field_54; float field_58; } __repair_record_arg0;
void func_8029C5E4(void *arg0) {
    __typeof__(D_8002C1B0) mode;
 f32 temp_fv0,temp_fv0_2,temp_fv0f,temp_fv1,temp_fv1f;
 s32 var_v1,var_v1_2; s32 *var_a0; u8 sp[16];
 ((__repair_record_arg0*)arg0)->field_0 += ((__repair_record_arg0*)arg0)->field_18*D_8007DB78.dt;
 ((__repair_record_arg0*)arg0)->field_4 += ((__repair_record_arg0*)arg0)->field_1C*D_8007DB78.dt;
 ((__repair_record_arg0*)arg0)->field_8 += ((__repair_record_arg0*)arg0)->field_20*D_8007DB78.dt;
 ((__repair_record_arg0*)arg0)->field_1C -= D_8007DB78.dt * *((f32*)0x215C34);
 func_80297174(arg0, 0.89f);
 temp_fv0=((__repair_record_arg0*)arg0)->field_54-D_8007DB78.dt;
 ((__repair_record_arg0*)arg0)->field_54=temp_fv0;
 if(temp_fv0<=0.0f) ((__repair_record_arg0*)arg0)->field_54=0.0f;
 D_8002C1B0=func_80296738(7);
 temp_fv0_2=(((__repair_record_arg0*)arg0)->field_54 / ((__repair_record_arg0*)arg0)->field_50) * *((f32*)0x215C38);
 temp_fv0f=*((f32*)0x215C3C);
 if(!(temp_fv0f<=temp_fv0_2)){var_v1=(s32)temp_fv0_2;var_a0=(s32*)0x80080000;}
 else {var_v1=(s32)(temp_fv0_2-temp_fv0f)|0x80000000;var_a0=&D_8007BAB4;}
 *(s32*)(sp+0x30)=var_v1;
 do { do { mode = D_8002C1B0; } while (0); } while (0);
 if (mode != 0){
 temp_fv1f=*((f32*)0x215C40); temp_fv1=((__repair_record_arg0*)arg0)->field_58;
 if(!(temp_fv1f<=temp_fv1))var_v1_2=(s32)temp_fv1*0x10;
 else var_v1_2=((s32)(temp_fv1-temp_fv1f)|0x80000000)*0x10;
 do { do { do { func_8021E990(((__repair_record_arg0*)arg0)->field_0,((__repair_record_arg0*)arg0)->field_4,&D_8002C1B0,((u8*)var_a0)[3],((__repair_record_arg0*)arg0)->field_8,((__repair_record_arg0*)arg0)->field_4C* *((f32*)0x215C44),D_8002C1B0+var_v1_2); } while (0); } while (0); } while (0);
 }
}
