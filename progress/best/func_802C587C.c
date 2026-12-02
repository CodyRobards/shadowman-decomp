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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8023DF7C();
s32 func_802BAAF8(void);
s32 func_802C4308();
s32 func_802C5290();
s32 func_802C651C();
f32 func_802C880C();
extern s32 D_8002D420;
extern char D_8006A510[];
extern char D_80075518[];
extern char D_80075568[];
extern char D_80075598[];

void func_802C587C(void) {
    s32 *hoist_D_8006A510;
    f32 sp18; s32 sp1C; s32 sp20; f32 sp28[3]; f32 sp38; f32 sp3C; f32 sp40;
    f32 temp_f0; f32 temp_f0_2; f32 temp_f0_3; f32 temp_f0_4; f32 temp_f10; f32 temp_f11; f32 temp_f12; f32 temp_f12_2; f32 temp_f13; f32 temp_f14; f32 temp_f15; f32 temp_f17; f32 temp_f17_2; f32 temp_f17_3; f32 temp_f2; f32 temp_f3; f32 temp_f3_2; f32 temp_f4; f32 temp_f4_2; f32 temp_f5; f32 temp_f6; f32 temp_f6_2; f32 temp_f7; f32 temp_f7_2; f32 temp_f8; f32 temp_f9; f32 var_f17; void *temp_s0; void *temp_v0;
  f32 temp;
    if ((func_802C4308() == 0) || (D_8002D420 & 8)) {
        func_802C5290(); func_802C651C(); temp_v0 = D_80075598 + 4; temp_f0 = *(f32 *)0x2184B0; sp1C=0; sp20=0;
        temp_f7 = (*(f32 *)((s8 *)D_80075598 + 4));
        temp_f7 *= temp_f0; sp18=temp_f0; temp_f17=(*(f32 *)((s8 *)&sp18 + 4)); temp_f12=(*(f32 *)((s8 *)temp_v0 + 4)); temp_f6=(*(f32 *)((s8 *)&sp18 + 8)); temp_f11=(*(f32 *)((s8 *)temp_v0 + 8));
        temp_f4=(*(f32 *)((s8 *)temp_v0 + 0xC))*temp_f0; temp_f9=(*(f32 *)((s8 *)temp_v0 + 0x10)); temp_f10=(*(f32 *)((s8 *)temp_v0 + 0x14)); temp_f3 = (*(f32 *)((s8 *)temp_v0 + 0x18));
 temp_f3 *= temp_f0; temp_f15=(*(f32 *)((s8 *)temp_v0 + 0x1C)); temp_f14=(*(f32 *)((s8 *)temp_v0 + 0x20));
        temp_f2= ((temp_f17*temp_f12)+(temp_f6*temp_f11)) + (temp_f7); temp_s0=temp_v0-0x34; sp1C=0; temp_f5 = (temp_f4);
 temp_f5 += ((temp_f6*temp_f10)) + ((temp_f17*temp_f9)); temp_f8=(*(f32 *)((s8 *)temp_s0 + 0x24)); temp_f17_2 = temp_f17 * temp_f15;
 temp_f17_2 = temp_f17_2 + (temp_f6*temp_f14);
 temp_f17_2 = temp_f17_2 + temp_f3; sp20=*(s32 *)0x2184B4;
        sp28[0]=temp_f2; temp_f6_2=(*(f32 *)((s8 *)temp_s0 + 0x28)); temp_f13=(*(f32 *)((s8 *)temp_s0 + 0x2C)); sp28[1]=temp_f5; sp28[2]=temp_f17_2; sp28[0]=temp_f2+temp_f8; sp28[1]=temp_f5+temp_f6_2; sp28[2]=temp_f17_2+temp_f13;
        temp_f0_2=(*(f32 *)((s8 *)&sp18 + 4)); temp_f12_2=temp_f0_2*temp_f12; temp_f17_3=(*(f32 *)((s8 *)&sp18 + 8)); temp_f7_2=temp_f7+temp_f12_2+(temp_f17_3*temp_f11); temp_f4_2=temp_f4+(temp_f0_2*temp_f9)+(temp_f17_3*temp_f10); temp_f3_2=temp_f3+(temp_f0_2*temp_f15)+(temp_f17_3*temp_f14);
        sp38=temp_f7_2; sp3C=temp_f4_2; sp40=temp_f3_2; sp38=temp_f7_2+temp_f8; sp3C=temp_f4_2+temp_f6_2; sp40=temp_f3_2+temp_f13; func_802BAAF8();
        hoist_D_8006A510 = D_8006A510;
        if ((*(s32 **)((s8 *)hoist_D_8006A510 + 0x90))==NULL) goto block_18;
        if ((*(s32 *)((s8 *)hoist_D_8006A510 + 0x78))==0) goto block_18;
        if (!((*(u8 *)((s8 *)(*(s32 **)((s8 *)hoist_D_8006A510 + 0x90)) + 1))&8)) goto block_18;
        temp_f0_3=func_802C880C((*(s32 **)((s8 *)hoist_D_8006A510 + 0x90))); temp_f0_4=*(f32 *)0x2184B8; var_f17=fabsf(temp_f0_3-(*(f32 *)((s8 *)temp_s0 + 0x1C)));
        if(temp_f0_4<var_f17) var_f17-=temp_f0_4;
        if(var_f17<*(f32 *)0x2184BC){(*(f32 *)((s8 *)temp_s0 + 0x1C))=temp_f0_3; return;}
        if(*(f32 *)0x2184C0<var_f17){(*(f32 *)((s8 *)temp_s0 + 0x1C))=temp_f0_3; return;}
        goto block_18;
    }
block_18: func_8023DF7C(D_80075568,D_80075518,0x35,0xA,0x1E,2);
}
