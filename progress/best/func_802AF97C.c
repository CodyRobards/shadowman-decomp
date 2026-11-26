/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_802244AC(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_802383C0(M2C_UNK *);                   /* extern */
M2C_UNK func_802397D0(s32);                         /* extern */
M2C_UNK func_8023981C(s32);                         /* extern */
M2C_UNK func_802398C8(f32 *, f32 *, f32 *);         /* extern */
M2C_UNK func_8023B094(M2C_UNK *);                   /* extern */
M2C_UNK func_8026CB44(M2C_UNK *, M2C_UNK);          /* extern */
s32 func_80296738();                 /* extern */
void *func_802968C0(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK func_802AFE30(s32, void *);                 /* extern */
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;

void func_802AF97C(void *arg0) {
    M2C_UNK sp10;
    s32 sp28;
    f32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    f32 sp40;
    f32 sp44;
    void *sp74;
    s32 sp78;
    s32 sp7C;
    s8 sp80;
    s32 sp90;
    f32 spA0;
    f32 spA4;
    f32 spA8;
    f32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spC4;
    f32 spC8;
    f32 spCC;
    f32 spD0;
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

    if (M2C_FIELD(arg0, s8 *, 0x51) == 3) {
        temp_v0 = func_80296738(0x28);
        sp90 = temp_v0;
        if (temp_v0 != 0) {
            sp34 = M2C_FIELD(arg0, s32 *, 0x54);
            sp38 = M2C_FIELD(arg0, s32 *, 0x58);
            sp3C = M2C_FIELD(arg0, s32 *, 0x5C);
            sp30 = 0;
            sp28 = 0;
            sp40 = *(f32 *)0x216814;
            sp2C = M2C_FIELD(arg0, f32 *, 0x88);
            sp74 = func_802968C0(0x12, 0);
            sp7C = 0;
            sp78 = 0;
            sp80 = 0xFF;
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x216818;
            temp_f7 = *(f32 *)0x21681C;
            if (temp_f7 <= temp_f0) {
                var_v1 = (s32) (temp_f0 - temp_f7) | 0x80000000;
            } else {
                var_v1 = (s32) temp_f0;
            }
            sp80 = (s8) var_v1;
            if ((sp90 != 0) && (sp74 != NULL)) {
                func_8026CB44(&sp10, 0);
                var_a0 = 0;
                if (M2C_FIELD(sp74, u16 *, 0x3A) != 0) {
                    var_v1_2 = M2C_FIELD(sp74, s32 *, 0x28) + 5;
                    temp_f2 = *(f32 *)0x216824;
                    __repair_rows: {
                        M2C_FIELD(var_v1_2, s8 *, 2) = 0xFF;
                        temp_f0_2 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216820;
                        if (temp_f2 <= temp_f0_2) {
                            var_v0 = (s32) (temp_f0_2 - temp_f2) | 0x80000000;
                            M2C_FIELD(var_v1_2, s8 *, -1) = var_v0;
                        } else {
                            var_v0 = (s8) (s32) temp_f0_2;
                            M2C_FIELD(var_v1_2, s8 *, -1) = var_v0;
                        }
                        M2C_FIELD(var_v1_2, s8 *, 1) = var_v0;
                        M2C_FIELD(var_v1_2, s8 *, 0) = var_v0;
                        var_a0 += 1;
                        var_v1_2 += 8;
                    }
if (var_a0 < (u16) M2C_FIELD(sp74, u16 *, 0x3A)) goto __repair_rows;
                }
                spAC = 0.0f;
                spA8 = 0.0f;
                spA4 = 0.0f;
                spBC = 0.0f;
                spB8 = 0.0f;
                spB4 = 0.0f;
                spCC = 0.0f;
                spC8 = 0.0f;
                spC4 = 0.0f;
                temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x20);
                spC0 = temp_f0_3;
                spB0 = temp_f0_3;
                spA0 = temp_f0_3;
                temp_v0_2 = func_80296738(0x28, sp74);
                sp90 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    func_802397D0(D_8005EA2C + 0x3C);
                    func_8023B094(&sp10);
                    func_802398C8(&sp44, &spA0, &spD0);
                    temp_a0 = D_8005EA2C + 0x3C;
                    func_802398C8(temp_a0, &spD0, temp_a0);
                    func_802383C0(&sp10);
                    D_8002C1B0 = sp90;
                    func_802244AC(&sp10, 1);
                    func_8023981C(D_8005EA2C + 0x3C);
                    temp_f7_2 = *(f32 *)0x21682C;
                    sp2C = -M2C_FIELD(arg0, f32 *, 0x88) * *(f32 *)0x216828;
                    spA0 = M2C_FIELD(arg0, f32 *, 0x20) * temp_f7_2;
                    spB0 = M2C_FIELD(arg0, f32 *, 0x20) * temp_f7_2;
                    spC0 = M2C_FIELD(arg0, f32 *, 0x20) * temp_f7_2;
                    func_802397D0(D_8005EA2C + 0x3C);
                    func_8023B094(&sp10);
                    func_802398C8(&sp44, &spA0, &spD0);
                    temp_a0_2 = D_8005EA2C + 0x3C;
                    func_802398C8(temp_a0_2, &spD0, temp_a0_2);
                    func_802383C0(&sp10);
                    D_8002C1B0 = sp90;
                    func_802244AC(&sp10, 1);
                    func_8023981C(D_8005EA2C + 0x3C);
                    goto block_19;
                }
            }
        }
    } else {
block_19:
        temp_v0_3 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
        var_s1 = 0;
        if (temp_v0_3 != NULL) {
            var_s0 = temp_v0_3;
            do {
                temp_a0_3 = M2C_FIELD(var_s0, s32 *, 0x30);
                if (temp_a0_3 != 0) {
                    func_802AFE30(temp_a0_3, arg0);
                }
                var_s1 += 1;
                var_s0 += 4;
            } while (var_s1 < 0xAU);
        }
    }
}
