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

s32 func_802244AC();
s32 func_802383C0();
s32 func_802397D0();
s32 func_8023981C();
s32 func_802398C8();
s32 func_8023B094();
s32 func_8026CB44();
s32 func_80296738();
void *func_802968C0();
s32 func_802AFE30();
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;

void func_802AF97C(void *arg0) {
    u8 sp10[0x18];
    s32 sp28[7];
    u8 sp44[0x34];
    void *sp74;
    s32 sp78[2];
    unsigned short sp80;
    s32 sp90;
    f32 spA0[12];
    u8 spD0[0x30];
    f32 *temp_a0;
    f32 *temp_a0_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f7;
    f32 temp_f7_2;
    s32 temp_a0_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;
    s8 var_v0;
    u32 var_a0;
    u32 var_s1;
    void *temp_v0_3;
    void *var_s0;
    void *var_v1_2;
    float temp;

    if ((*(s8 *)((s8 *)arg0 + 0x51)) == 3) {
        temp_v0 = func_80296738(0x28);
        sp90 = temp_v0;
        if (temp_v0 != 0) {
            sp28[3] = (*(s32 *)((s8 *)arg0 + 0x54));
            sp28[4] = (*(s32 *)((s8 *)arg0 + 0x58));
            sp28[5] = (*(s32 *)((s8 *)arg0 + 0x5C));
            sp28[0] = 0;
            sp28[0] = 0;
            sp28[6] = *(f32 *)0x216814;
            sp28[1] = (*(f32 *)((s8 *)arg0 + 0x88));
            sp74 = func_802968C0(0x12, 0);
            sp78[1] = 0;
            sp78[0] = 0;
            sp80 = 0xFF;
            temp_f0 = (*(f32 *)((s8 *)arg0 + 0x30)) * *(f32 *)0x216818;
            temp_f7 = *(f32 *)0x21681C;
            if (temp_f7 <= temp_f0) {
                var_v1 = (s32) (temp_f0 - temp_f7) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f0;
            }
            sp80 = (s8) var_v1;
            if ((sp90 != 0) && (sp74 != NULL)) {
                func_8026CB44(sp10, 0);
                var_a0 = 0;
                if ((*(u16 *)((s8 *)sp74 + 0x3A)) != 0) {
                    var_v1_2 = (*(s32 *)((s8 *)sp74 + 0x28)) + 5;
                    temp_f2 = *(f32 *)0x216824;
                    __repair_rows: {
                        (*(u8 *)((s8 *)var_v1_2 + 2)) = 0xFF;
                        temp_f0_2 = ((*(f32 *)((s8 *)arg0 + 0x30)) / (*(f32 *)((s8 *)arg0 + 0x2C))) * *(f32 *)0x216820;
                        if (temp_f2 <= temp_f0_2) {
                            var_v0 = (s32) (temp_f0_2 - temp_f2) | 0x80000000;
                            (*(s8 *)((s8 *)var_v1_2 + (-1))) = var_v0;
                        } else {
                            var_v0 = (s8) (s32) temp_f0_2;
                            (*(s8 *)((s8 *)var_v1_2 + (-1))) = var_v0;
                        }
                        (*(s8 *)((s8 *)var_v1_2 + 1)) = var_v0;
                        (*(s8 *)((s8 *)var_v1_2 + 0)) = var_v0;
                        var_a0 += 1;
                        var_v1_2 += 8;
                    }
if (var_a0 < (u16) (*(u16 *)((s8 *)sp74 + 0x3A))) goto __repair_rows;
                }
                temp = 0.0f;
                spA0[3] = temp;
                spA0[2] = temp;
                spA0[1] = temp;
                spA0[7] = temp;
                spA0[6] = temp;
                spA0[5] = temp;
                spA0[11] = temp;
                spA0[10] = temp;
                spA0[9] = temp;
                temp_f0_3 = (*(f32 *)((s8 *)arg0 + 0x20));
                spA0[8] = temp_f0_3;
                spA0[4] = temp_f0_3;
                spA0[0] = temp_f0_3;
                temp_v0_2 = func_80296738(0x28);
                sp90 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    func_802397D0(D_8005EA2C + 0x3C);
                    func_8023B094(sp10);
                    func_802398C8(sp44, spA0, spD0);
                    temp_a0 = D_8005EA2C + 0x3C;
                    func_802398C8(temp_a0, spD0, temp_a0);
                    func_802383C0(sp10);
                    D_8002C1B0 = sp90;
                    func_802244AC(sp10, 1);
                    func_8023981C(D_8005EA2C + 0x3C);
                    temp_f7_2 = *(f32 *)0x21682C;
                    sp28[1] = -(*(f32 *)((s8 *)arg0 + 0x88)) * *(f32 *)0x216828;
                    spA0[0] = (*(f32 *)((s8 *)arg0 + 0x20)) * temp_f7_2;
                    spA0[4] = (*(f32 *)((s8 *)arg0 + 0x20)) * temp_f7_2;
                    spA0[8] = (*(f32 *)((s8 *)arg0 + 0x20)) * temp_f7_2;
                    func_802397D0(D_8005EA2C + 0x3C);
                    func_8023B094(sp10);
                    func_802398C8(sp44, spA0, spD0);
                    temp_a0_2 = D_8005EA2C + 0x3C;
                    func_802398C8(temp_a0_2, spD0, temp_a0_2);
                    func_802383C0(sp10);
                    D_8002C1B0 = sp90;
                    func_802244AC(sp10, 1);
                    func_8023981C(D_8005EA2C + 0x3C);
                    goto block_19;
                }
            }
        }
    } else {
block_19:
        temp_v0_3 = (*(s32 **)((s8 *)arg0 + 0xC));
        var_s1 = 0;
        if (temp_v0_3 != NULL) {
            var_s0 = temp_v0_3;
            do {
                temp_a0_3 = (*(s32 *)((s8 *)var_s0 + 0x30));
                if (temp_a0_3 != 0) {
                    func_802AFE30(temp_a0_3, arg0);
                }
                var_s1 += 1;
                var_s0 += 4;
            } while (var_s1 < 0xAU);
        }
    }
}
