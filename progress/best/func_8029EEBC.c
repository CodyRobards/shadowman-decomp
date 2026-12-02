/* saved draft */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
f32 func_8011B7E0(f32,f32); void *func_8021E37C(M2C_UNK); M2C_UNK func_8021E81C(void*,M2C_UNK,M2C_UNK,M2C_UNK,s32,void*); M2C_UNK func_8025DAB8(f32*,f32*); void *func_80296738(M2C_UNK); extern void *D_8002C1B0,*D_8005EA2C,*D_8006A4FC;
typedef struct {
    f32 m0;
    char pad4[0x4];
    f32 m8;
} Rec_func_8029EEBC_D_8006A4FC;
typedef struct {
    char pad0[0xD8];
    f32 mD8;
    void *mDC;
} Rec_func_8029EEBC_arg0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_8029EEBC_temp_s1;
typedef struct {
    f32 m0;
    char pad4[0x4];
    f32 m8;
} Rec_func_8029EEBC_var_v1;
typedef struct {
    s16 m0;
    s16 m2;
    s16 m4;
} Rec_func_8029EEBC_var_a0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_8029EEBC_D_8005EA2C;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
    char pad10[0x6];
    s16 m16;
    s16 m18;
    s16 m1A;
    s32 m1C;
    char pad20[0x6];
    s16 m26;
    s16 m28;
    s16 m2A;
    s32 m2C;
    char pad30[0x6];
    s16 m36;
    s16 m38;
    s16 m3A;
    s32 m3C;
} Rec_func_8029EEBC_temp_v0;
typedef struct {
    char pad0[0x4];
    u8 m4;
    u8 m5;
} Rec_func_8029EEBC_D_8002C1B0;

void func_8029EEBC(void *arg0) {
union { unsigned char bytes[144]; struct{f32 value;}sp18; struct{unsigned char pad[4];f32 value;}sp1C; struct{unsigned char pad[8];f32 value;}sp20; struct{unsigned char pad[16];f32 value;}sp28; struct{unsigned char pad[20];f32 value;}sp2C; struct{unsigned char pad[24];f32 value;}sp30; struct{unsigned char pad[32];f32 value;}sp38; struct{unsigned char pad[40];f32 value;}sp40; struct{unsigned char pad[44];f32 value;}sp44; struct{unsigned char pad[52];f32 value;}sp4C; struct{unsigned char pad[56];f32 value;}sp50; struct{unsigned char pad[64];f32 value;}sp58; struct{unsigned char pad[80];f32 value;}sp68; struct{unsigned char pad[84];f32 value;}sp6C; struct{unsigned char pad[88];s32 value;}sp70; f32 sp78_value; struct{unsigned char pad[104];f32 value;}sp80; f32 sp84_value; struct{unsigned char pad[116];f32 value;}sp8C; struct{unsigned char pad[120];f32 value;}sp90; struct{unsigned char pad[128];f32 value;}sp98; struct{unsigned char pad[132];f32 value;}sp9C; struct{unsigned char pad[140];f32 value;}spA4;}m;
f32 *var_v1,temp_fa0,temp_fv0,temp_fv0_2,temp_fv0f,temp_fv1,temp_fv1f; s32 var_a2; void *temp_s1,*temp_v0,*temp_v0_2,*var_a0;
m.sp18.value=(((Rec_func_8029EEBC_D_8006A4FC *) D_8006A4FC)->m0);m.sp20.value=(((Rec_func_8029EEBC_D_8006A4FC *) D_8006A4FC)->m8);
if(arg0!=NULL){temp_s1=(((Rec_func_8029EEBC_arg0 *) arg0)->mDC);if(temp_s1!=NULL){temp_v0=func_8021E37C(4);if(temp_v0!=NULL){m.sp1C.value=(((Rec_func_8029EEBC_arg0 *) arg0)->mD8);temp_v0_2=func_80296738(0x1A);D_8002C1B0=temp_v0_2;if(temp_v0_2!=NULL){temp_fa0=(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m0);temp_fv0=(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m8);m.sp68.value=func_8011B7E0(sqrtf(temp_fa0*temp_fa0+temp_fv0*temp_fv0),-(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m4));m.sp6C.value=func_8011B7E0(-(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m0),-(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m8));m.sp70.value=0;func_8025DAB8(&m.sp68.value,&m.sp38.value);temp_fv0f=*(f32*)0x215DE8;temp_fv1=*(f32*)0x215DEC;temp_fv0_2=-temp_fv0f;m.sp78_value=temp_fv0_2;m.sp80.value=temp_fv0_2;m.sp84_value=temp_fv0f;m.sp8C.value=temp_fv0_2;m.sp90.value=temp_fv0f;m.sp98.value=M2C_BITWISE(f64,temp_fv0_2);m.spA4.value=temp_fv0f;m.sp18.value-=(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m0)*temp_fv1;m.sp1C.value-=(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m4)*temp_fv1;var_a2=0;m.sp20.value-=(((Rec_func_8029EEBC_temp_s1 *) temp_s1)->m8)*temp_fv1;for (; var_a2 < 4; var_a2++) {temp_fv1f=(((Rec_func_8029EEBC_var_v1 *) ((&m.sp78_value) + var_a2 * 12))->m0)*m.sp38.value+(((Rec_func_8029EEBC_var_v1 *) ((&m.sp78_value) + var_a2 * 12))->m8)*m.sp40.value+m.sp18.value;m.sp28.value=temp_fv1f;m.sp2C.value=(((Rec_func_8029EEBC_var_v1 *) ((&m.sp78_value) + var_a2 * 12))->m0)*m.sp44.value+(((Rec_func_8029EEBC_var_v1 *) ((&m.sp78_value) + var_a2 * 12))->m8)*m.sp4C.value+m.sp1C.value;m.sp30.value=(((Rec_func_8029EEBC_var_v1 *) ((&m.sp78_value) + var_a2 * 12))->m0)*m.sp50.value+(((Rec_func_8029EEBC_var_v1 *) ((&m.sp78_value) + var_a2 * 12))->m8)*m.sp58.value+m.sp20.value;(((Rec_func_8029EEBC_var_a0 *) (temp_v0 + var_a2 * 16))->m0)=(s16)(s32)(temp_fv1f-(((Rec_func_8029EEBC_D_8005EA2C *) D_8005EA2C)->m0));(((Rec_func_8029EEBC_var_a0 *) (temp_v0 + var_a2 * 16))->m2)=(s16)(s32)(m.sp2C.value-(((Rec_func_8029EEBC_D_8005EA2C *) D_8005EA2C)->m4));(((Rec_func_8029EEBC_var_a0 *) (temp_v0 + var_a2 * 16))->m4)=(s16)(s32)(m.sp30.value-(((Rec_func_8029EEBC_D_8005EA2C *) D_8005EA2C)->m8));}(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m6)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->mA)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m8)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->mC)=-0x80;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m16)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m1A)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m1C)=-0x80;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m26)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m18)=(s16)((((Rec_func_8029EEBC_D_8002C1B0 *) D_8002C1B0)->m4)<<6);(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m28)=(s16)((((Rec_func_8029EEBC_D_8002C1B0 *) D_8002C1B0)->m4)<<6);(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m2C)=-0x80;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m36)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m38)=0;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m2A)=(s16)((((Rec_func_8029EEBC_D_8002C1B0 *) D_8002C1B0)->m5)<<6);(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m3C)=-0x80;(((Rec_func_8029EEBC_temp_v0 *) temp_v0)->m3A)=(s16)((((Rec_func_8029EEBC_D_8002C1B0 *) D_8002C1B0)->m5)<<6);if(D_8002C1B0!=NULL)func_8021E81C(temp_v0,0,0,4,0,D_8002C1B0);}}}}
}
