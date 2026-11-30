/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK func_8025DAB8(f32 *, M2C_UNK *);            /* extern */
M2C_UNK func_8025DCDC(s32, s32, s32, s32);          /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, M2C_UNK *);           /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern s32 D_8002C874;
extern s32 D_8002C884;

typedef struct { f32 x, y, z; } F32x3;
void func_802B471C(void *arg0) {
    char sp10[0x18];
    f32 sp28[7];
    char sp44[0x30];
    s32 sp74[3];
    u8 sp80;
    s32 sp90;
s32 __repair_phase_sp90;
  s32 __repair_phase_sp90_b1;
    f32 spA0[3];
    f32 spB0[3];
    f32 temp_f0;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    
    
    u8 temp_v0;
    u8 var_s2;

    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        *(F32x3 *)&sp28[3] = *(F32x3 *)((char *)(arg0) + 0x54);
        *(F32x3 *)&sp28[0] = *(F32x3 *)((char *)(arg0) + 0x84);
        sp74[0] = func_802968C0(0x24, 0);
        sp74[2] = 0;
        sp74[1] = 0;
        sp80 = 0xFF;
        __repair_phase_sp90 = func_80296738(D_8002C884);
        sp28[6] = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
        func_802A5D00(arg0 + 0x6C, sp44);
        if (__repair_phase_sp90 != 0) {
            func_8025DD7C(sp10, 2, 6, -1);
            spA0[0] = M2C_FIELD(arg0, f32 *, 0x54) - (2.0f * M2C_FIELD(arg0, f32 *, 0x6C));
            spA0[1] = M2C_FIELD(arg0, f32 *, 0x58) - (2.0f * M2C_FIELD(arg0, f32 *, 0x70));
            spA0[2] = M2C_FIELD(arg0, f32 *, 0x5C) - (2.0f * M2C_FIELD(arg0, f32 *, 0x74));
            spB0[0] = M2C_FIELD(arg0, f32 *, 0x84) - (2.0f * M2C_FIELD(arg0, f32 *, 0x90));
            var_s2 = sp80;
            spB0[1] = M2C_FIELD(arg0, f32 *, 0x88) - (2.0f * M2C_FIELD(arg0, f32 *, 0x94));
            __repair_phase_sp90_b1 = 0;
            spB0[2] = M2C_FIELD(arg0, f32 *, 0x8C) - (2.0f * M2C_FIELD(arg0, f32 *, 0x98));
loop_3:
            spA0[0] -= 2.0f * M2C_FIELD(arg0, f32 *, 0x6C);
            spA0[1] -= 2.0f * M2C_FIELD(arg0, f32 *, 0x70);
            spA0[2] -= 2.0f * M2C_FIELD(arg0, f32 *, 0x74);
            spB0[0] -= 2.0f * M2C_FIELD(arg0, f32 *, 0x90);
            temp_v0 = var_s2 - (sp80 / 5);
            var_s2 = temp_v0;
            spB0[1] -= 2.0f * M2C_FIELD(arg0, f32 *, 0x94);
            __repair_phase_sp90_b1 += 1;
            spB0[2] -= 2.0f * M2C_FIELD(arg0, f32 *, 0x98);
            *(F32x3 *)&sp28[3] = *(F32x3 *)&spA0[0];
            *(F32x3 *)&sp28[0] = *(F32x3 *)&spB0[0];
            sp80 = temp_v0;
            func_8025DD7C(sp10, 2, 6, -1);
            if ((u32) (__repair_phase_sp90_b1 & 0xFF) < 3U) {
                goto loop_3;
            }
        }
    } else {
        temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216A84;
        temp_f7 = *(f32 *)0x216A88;
        if (temp_f7 <= temp_f0) {
            __repair_phase_sp90 = ((s32) (temp_f0 - temp_f7) | 0x80000000) & 0xFF;
        } else {
            __repair_phase_sp90 = (s32) temp_f0 & 0xFF;
        }
        if (__repair_phase_sp90 != 0) {
            *(F32x3 *)&sp28[3] = *(F32x3 *)((char *)(arg0) + 0x54);
            *(F32x3 *)&sp28[0] = *(F32x3 *)((char *)(arg0) + 0x84);
            sp74[0] = func_802968C0(0x23, 0);
            sp74[2] = 0;
            sp74[1] = 0;
            sp80 = 0xFF;
            sp90 = func_80296738(D_8002C874);
            temp_f7_2 = *(f32 *)0x216A8C;
            sp28[6] = temp_f7_2 - ((M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * temp_f7_2);
            func_8025DAB8(sp28, sp44);
            func_8025DCDC(__repair_phase_sp90, __repair_phase_sp90, __repair_phase_sp90, __repair_phase_sp90);
            func_8025DD7C(sp10, 6, 0x46, -1);
            temp_f7_3 = *(f32 *)0x216A90;
            sp28[0] += temp_f7_3;
            sp28[1] += temp_f7_3;
            sp28[2] += temp_f7_3;
            func_8025DAB8(sp28, sp44);
            func_8025DD7C(sp10, 6, 0x46, -1);
        }
    }
}
