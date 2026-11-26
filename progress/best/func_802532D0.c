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

s32 func_80109318(M2C_UNK, void *, M2C_UNK);        /* extern */
M2C_UNK func_80109A78(s32);                         /* extern */
M2C_UNK func_8023A0DC(f32, M2C_UNK, M2C_UNK, f32 *, void *); /* extern */
M2C_UNK func_80254840(void *, M2C_UNK);             /* extern */
extern s32 D_8002DDA4;
extern void *D_8005EA2C;
extern f32 D_80074BC0;

void func_802532D0(void *arg0) {
    s32 sp1C;
    s32 sp20;
    f32 sp18;
    s32 temp_a0;
    s32 temp_v1_2;
    s32 var_s2;
    u32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    if (M2C_FIELD(temp_s0, u32 *, 0) != 3) {
        func_80254840(temp_s1, 0x471C4000);
    }
    temp_v1 = M2C_FIELD(temp_s0, u32 *, 0);
    if (temp_v1 != 3) {
        if (temp_v1 >= 4U) {
            if (temp_v1 != 4) {
                return;
            }
            temp_a0 = M2C_FIELD(temp_s0, s32 *, 0x20);
            var_s2 = (s32) -(D_80074BC0 * *(f32 *)0x20337C);
            temp_v1_2 = M2C_FIELD(temp_s0, s32 *, 0x1C) - var_s2;
            M2C_FIELD(temp_s0, s32 *, 0x1C) = temp_v1_2;
            if (temp_v1_2 >= temp_a0) {
                var_s2 += temp_v1_2 - temp_a0;
                M2C_FIELD(temp_s0, s32 *, 0x1C) = temp_a0;
                M2C_FIELD(temp_s0, u32 *, 0) = 5U;
                if (D_8002DDA4 != -1) {
                    func_80109A78(D_8002DDA4);
                    D_8002DDA4 = -1;
                }
            }
            func_8023A0DC((f32) var_s2, 0, 0, &sp18, temp_s1 + 0x34);
            M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + sp18);
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x28) + sp1C);
            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + sp20);
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0x1C) = 0;
            M2C_FIELD(temp_s0, u32 *, 0) = 3U;
            D_8002DDA4 = -1;
            M2C_FIELD(temp_s0, s32 *, 0x20) = (s32) ((f32) M2C_FIELD(M2C_FIELD(temp_s1, M2C_UNK **, 0x64), u16 *, 0x12) * *(f32 *)0x203378);
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == 1) {
        M2C_FIELD(temp_s0, u32 *, 0) = 4U;
        func_80109318(0xF0, D_8005EA2C, 0);
        D_8002DDA4 = func_80109318(-1, temp_s1 + 0x24, 1);
    }
}
