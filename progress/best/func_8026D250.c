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

extern unsigned char D_8007DB83;
extern float D_8007DB8C;
s32 func_8021E37C();
s32 func_8021E81C();
s32 func_80222BA8(s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32); /* extern */
s32 func_80296738();
extern char D_20E514[];
extern char D_20E524[];
extern char D_20E528[];
extern s32 D_8002C1B0;
extern s32 D_80030F74;
extern char D_80075B48[];
extern char D_8007DB78[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xe0, 0xe4, 0xe8, 0xec, 0xf0, 0xf4, 0xf8, 0xfc, 0x100, 0x104, 0x110, 0x114, 0x120, 0x124, 0x130, 0x134, 0x140, 0x144, 0x150, 0x154], gap at: 0x108. */
#define sp30 (*(s32 *)(sp + 0x30))
#define unksp33 (*(s32 *)(sp + 0x33))
#define sp40 (*(s32 *)(sp + 0x40))
#define sp44 (*(s32 *)(sp + 0x44))
#define sp48 (*(s32 *)(sp + 0x48))
#define sp4C (*(s32 *)(sp + 0x4C))
#define sp50 (*(s32 *)(sp + 0x50))
#define sp54 (*(s32 *)(sp + 0x54))
#define sp58 (*(s32 *)(sp + 0x58))
#define sp5C (*(s32 *)(sp + 0x5C))
#define sp60 (*(s32 *)(sp + 0x60))
#define sp64 (*(s32 *)(sp + 0x64))
#define sp68 (*(s32 *)(sp + 0x68))
#define sp6C (*(s32 *)(sp + 0x6C))
#define sp70 (*(u8 *)(sp + 0x70))
#define sp71 (*(u8 *)(sp + 0x71))
#define sp72 (*(u8 *)(sp + 0x72))
#define sp74 (*(s32 *)(sp + 0x74))
#define sp78 (*(s32 *)(sp + 0x78))
#define sp7C (*(u8 *)(sp + 0x7C))
#define sp7D (*(u8 *)(sp + 0x7D))
#define sp7E (*(u8 *)(sp + 0x7E))
#define sp80 (*(f32 *)(sp + 0x80))
#define sp84 (*(f32 *)(sp + 0x84))
#define sp88 (*(f32 *)(sp + 0x88))
#define sp8C (*(f32 *)(sp + 0x8C))
#define sp90 (*(s32 *)(sp + 0x90))
#define sp94 (*(s32 *)(sp + 0x94))
#define sp98 (*(s32 *)(sp + 0x98))
#define sp9C (*(s32 *)(sp + 0x9C))
#define spA0 (*(u8 *)(sp + 0xA0))
#define spA1 (*(s32 *)(sp + 0xA1))
#define spA2 (*(s32 *)(sp + 0xA2))
#define spA8 (*(u8 *)(sp + 0xA8))
#define spA9 (*(s32 *)(sp + 0xA9))
#define spAA (*(s32 *)(sp + 0xAA))
#define spB0 (*(s32 *)(sp + 0xB0))
#define spB4 (*(s32 *)(sp + 0xB4))
#define spB8 (*(s32 *)(sp + 0xB8))
#define spBC (*(u32 *)(sp + 0xBC))
#define spC0 (*(u8 *)(sp + 0xC0))
#define spC4 (*(s32 * *)(sp + 0xC4))
#define spC8 (*(s32 * *)(sp + 0xC8))
#define spCC (*(s32 * *)(sp + 0xCC))
#define spD0 (*(s32 * *)(sp + 0xD0))
#define spD4 (*(f32 * *)(sp + 0xD4))
#define spD8 (*(s32 * *)(sp + 0xD8))
void func_8026D250(void) {
    u8 sp[344];
    s32 *var_s6;
    s32 *var_s4;
    char *var_s3;
    f32 temp_fs2f;
    f32 temp_fs3;
    f32 temp_fs3f;
    f32 temp_fs4;
    f32 temp_fs4f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1f;
    f32 var_fs0f;
    f32 var_fs1;
    f32 var_fs1f;
    f32 var_fs2;
    char *var_s1;
    s32 *var_t0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_fp;
    s32 var_s2;
    u32 var_s5;
    char *var_s0;
    u8 temp_v0_4;
    void *temp_v0_2;

    var_fs0f = 0.0f;
    spC0 = 0;
    sp90 = M2C_FIELD(D_20E514, s32 *, 0);
    sp94 = M2C_FIELD(D_20E514, s32 *, 4);
    sp98 = M2C_FIELD(D_20E514, s32 *, 8);
    sp9C = M2C_FIELD(D_20E514, s32 *, 0xC);
    spA0 = M2C_UNALIGNED32(D_20E524);
    spA8 = M2C_UNALIGNED32(D_20E528);
    var_fs1 = (f32) spA0;
    var_fs1f = (f32) spA1;
    var_fs2 = (f32) spA2;
    if (D_80030F74 != 0) {
        temp_v0 = func_80296738(0xC);
        spC4 = &spB0;
        var_s6 = D_80075B48;
        temp_fs4f = *(f32 *)0x20E52C;
        temp_fv0f = *(f32 *)0x20E530;
        temp_fs2f = *(f32 *)0x20E534;
        var_fp = 0x10;
        spBC = 0;
        spC8 = &spB4;
        spCC = &spB8;
        temp_fs4 = (f32) (spA8 - spA0) * temp_fv0f;
        spD0 = &sp40;
        spD4 = &sp80;
        temp_fs3f = (f32) (spA9 - spA1) * temp_fv0f;
        D_8002C1B0 = temp_v0;
        temp_fs3 = (f32) (spAA - spA2) * temp_fv0f;
loop_2:
        if (spBC >= (u32) (D_80030F74 - 1)) {
            spC0 = 1;
            goto block_23;
        }
        temp_fv1f = M2C_FIELD(var_s6, f32 *, 0xC);
        if (!(temp_fv1f <= 0.0f) || !(M2C_FIELD((var_fp + D_80075B48), f32 *, 0xC) <= 0.0f)) {
            spB0 = (s32) var_fs1;
            spB4 = (s32) var_fs1f;
            spB8 = (s32) var_fs2;
            sp40 = M2C_FIELD(var_s6, s32 *, 0);
            sp44 = M2C_FIELD(var_s6, s32 *, 4);
            sp48 = M2C_FIELD(var_s6, s32 *, 8);
            sp4C = M2C_FIELD(var_s6, s32 *, 0x1E0);
            sp50 = M2C_FIELD(var_s6, s32 *, 0x1E4);
            sp54 = M2C_FIELD(var_s6, s32 *, 0x1E8);
            temp_v0_2 = var_fp + D_80075B48;
            temp_fv1 = var_fs0f + temp_fs4f;
            sp58 = M2C_FIELD(temp_v0_2, s32 *, 0x1E0);
            sp5C = M2C_FIELD(temp_v0_2, s32 *, 0x1E4);
            sp60 = M2C_FIELD(temp_v0_2, s32 *, 0x1E8);
            sp64 = M2C_FIELD(temp_v0_2, s32 *, 0);
            sp68 = M2C_FIELD(temp_v0_2, s32 *, 4);
            sp6C = M2C_FIELD(temp_v0_2, s32 *, 8);
            temp_fv0f_2 = var_fs2 + temp_fs3;
            sp80 = var_fs0f;
            sp84 = var_fs0f;
            var_fs1 += temp_fs4;
            sp88 = temp_fv1;
            sp8C = temp_fv1;
            sp70 = M2C_FIELD(spC4, u8 *, 3);
            var_fs1f += temp_fs3f;
            sp71 = M2C_FIELD(spC8, u8 *, 3);
            spB0 = (s32) var_fs1;
            spB4 = (s32) var_fs1f;
            spB8 = (s32) temp_fv0f_2;
            sp72 = M2C_FIELD(spCC, u8 *, 3);
            var_fs2 = temp_fv0f_2;
            sp7C = M2C_FIELD(spC4, u8 *, 3);
            temp_fv0 = temp_fv1f * *(f32 *)0x20E538;
            sp7D = M2C_FIELD(spC8, u8 *, 3);
            sp7E = M2C_FIELD(spCC, u8 *, 3);
            sp74 = M2C_UNALIGNED32(sp70);
            sp78 = M2C_UNALIGNED32(sp7C);
            var_fs0f = temp_fv1;
            if (!(temp_fs2f <= temp_fv0)) {
                sp30 = (s32) temp_fv0;
            } else {
                sp30 = (s32) (temp_fv0 - temp_fs2f) | 0x80000000;
            }
            temp_v0_3 = func_8021E37C(4);
            var_s5 = 0;
            if (temp_v0_3 != 0) {
                var_t0 = &D_8002C1B0;
                var_s0 = &sp70;
                var_s4 = &sp90;
                var_s2 = temp_v0_3;
                var_s1 = spD0;
                var_s3 = spD4;
                var_a0 = var_s2;
                do {
                    temp_fv0_2 = *(f32 *)var_s3;
                    var_s3 += 4;
                    var_s2 += 0x10;
                    var_s5 += 1;
                    var_s4 += 4;
                    temp_v0 = (u8)(M2C_FIELD(var_s0, u8 *, 2));
                    var_s0 += 4;
                    temp_a1 = M2C_FIELD(var_s1, s32 *, 0);
                    temp_a2 = M2C_FIELD(var_s1, s32 *, 4);
                    temp_a3 = M2C_FIELD(var_s1, s32 *, 8);
                    var_s1 += 0xC;
                    spD8 = var_t0;
                    func_80222BA8(var_a0, temp_a1, temp_a2, temp_a3, 0, temp_fv0_2, *var_s4, (s32) M2C_FIELD(var_s0, u8 *, 0), (s32) M2C_FIELD(var_s0, u8 *, 1), (s32) temp_v0, (s32) unksp33, *var_t0 + 0x10);
                    var_a0 = var_s2;
                } while (var_s5 < 4U);
                if (D_8002C1B0 != 0) {
                    func_8021E81C(temp_v0_3, 0, 0, 4, 0, D_8002C1B0 + 0x10);
                }
                if (D_8007DB83 == 0) {
                    temp_fv1_2 = M2C_FIELD(var_s6, f32 *, 0xC);
                    if (temp_fv1_2 > 0.0f) {
                        M2C_FIELD(var_s6, f32 *, 0xC) = (f32) (temp_fv1_2 - (D_8007DB8C * *(f32 *)0x20E53C));
                    }
                    temp_fv1_3 = M2C_FIELD(var_s6, f32 *, 0x1EC);
                    if (temp_fv1_3 > 0.0f) {
                        M2C_FIELD(var_s6, f32 *, 0x1EC) = (f32) (temp_fv1_3 - (D_8007DB8C * *(f32 *)0x20E540));
                    }
                    if (M2C_FIELD(var_s6, f32 *, 0xC) < 0.0f) {
                        M2C_FIELD(var_s6, f32 *, 0xC) = 0.0f;
                    }
                    if (M2C_FIELD(var_s6, f32 *, 0x1EC) < 0.0f) {
                        M2C_FIELD(var_s6, f32 *, 0x1EC) = 0.0f;
                    }
                }
                goto block_23;
            }
        } else {
block_23:
            var_s6 += 0x10;
            var_fp += 0x10;
            spBC += 1;
            if (spC0 == 0) {
                goto loop_2;
            }
        }
    }
}
