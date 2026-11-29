typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);
s32 func_8023204C(f32, f32, s32);
M2C_UNK func_8025BF10(void *);
M2C_UNK func_80266D74(M2C_UNK, M2C_UNK *);
M2C_UNK func_8026E4CC(void *, M2C_UNK);
extern M2C_UNK D_24AB48;
extern M2C_UNK D_80052770;
extern f32 D_8005E9E0;
extern s32 D_8007338C;
extern f32 D_80074BC0;
void func_8024E1F8(void *arg0) {
f32 __repair_operand;

    void *temp_s0;
    void *temp_s1;
    s32 temp_v0;
    s32 temp_v1;
    f32 temp_fa1;
    f32 temp_fv0;
    u32 temp_copy;
    u32 t0, t1, t2;
    temp_s0 = M2C_FIELD(arg0, void **, 8);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 == 0) {
        t0 = M2C_FIELD(temp_s0, u32 *, 0x24);
        t1 = M2C_FIELD(temp_s0, u32 *, 0x28);
        t2 = M2C_FIELD(temp_s0, u32 *, 0x2C);
        M2C_FIELD(temp_s1, u32 *, 4) = t0;
        M2C_FIELD(temp_s1, u32 *, 8) = t1;
        M2C_FIELD(temp_s1, u32 *, 0xC) = t2;
        return;
    }
    temp_v0 = temp_v1 + M2C_FIELD(&D_80052770, s32 *, 4);
    M2C_FIELD(temp_s1, s32 *, 0) = temp_v0;
    if (temp_v0 >= 6) {
        if ((u32)(M2C_FIELD(arg0, u16 *, 0x14) - 0x3A) < 2U) {
            D_8007338C = 0x39;
            func_80266D74(2, &D_24AB48);
        }
        temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x10) - D_80074BC0;
        __repair_operand = M2C_FIELD(temp_s0, f32 *, 0x28);
        temp_fa1 = __repair_operand + temp_fv0;
        M2C_FIELD(temp_s0, f32 *, 0x10) = temp_fv0;
        M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fa1;
        if ((func_8023204C(M2C_FIELD(temp_s0, f32 *, 0x24), temp_fa1, M2C_FIELD(temp_s0, s32 *, 0x2C)) != 0) && (M2C_FIELD(temp_s0, f32 *, 0x28) < D_8005E9E0)) {
            t1 = M2C_FIELD(temp_s1, u32 *, 8);
            temp_copy = M2C_FIELD(temp_s1, u32 *, 4);
            t0 = M2C_FIELD(temp_s1, u32 *, 0xC);
            M2C_FIELD(temp_s0, u32 *, 0x24) = temp_copy;
            M2C_FIELD(temp_s0, u32 *, 0x28) = t1;
            M2C_FIELD(temp_s0, u32 *, 0x2C) = t0;
            func_8026E4CC(temp_s0, 0);
            func_80109318(0x151, (s8 *)temp_s0 + 0x24, 0);
            func_8025BF10(arg0);
        }
    }
    if (M2C_FIELD(temp_s1, s32 *, 0) >= 0x12D) {
        M2C_FIELD(temp_s0, u32 *, 0x24) = M2C_FIELD(temp_s1, u32 *, 4);
        t0 = M2C_FIELD(temp_s1, u32 *, 8);
        t1 = M2C_FIELD(temp_s1, u32 *, 0xC);
        M2C_FIELD(temp_s0, u32 *, 0x28) = t0;
        M2C_FIELD(temp_s0, u32 *, 0x2C) = t1;
        func_8026E4CC(temp_s0, 0);
        func_8025BF10(arg0);
    }
}
