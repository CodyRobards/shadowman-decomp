s32 func_80223F4C();
s32 func_80224240();
s32 func_802245B8();
s32 func_802249B0();
extern s32 D_8002C1B0;
extern s32 D_8005EA2C;

typedef struct {
    char pad0[0x64];
    void *m64;
} Rec_func_802244AC_arg0;
typedef struct {
    char pad0[0x3C];
    s32 m3C;
} Rec_func_802244AC_temp_a1;
typedef struct {
    char pad0[0x3C];
    f32 m3C;
} Rec_func_802244AC_temp_v0;

void func_802244AC(void *arg0, s32 arg1) {
    f32 temp_fv0;
    s16 temp_v1;
    s16 var_a0;
    s32 temp_v0_2;
    s32 var_s0;
    void *temp_a1;
    void *temp_v0;

    var_s0 = arg1;
    if (D_8002C1B0 != 0) {
        temp_a1 = (((Rec_func_802244AC_arg0 *) arg0)->m64);
        if ((((Rec_func_802244AC_temp_a1 *) temp_a1)->m3C) & 0x7F) {
            func_802245B8(arg0, temp_a1);
            return;
        }
        if (*(u16 *)((s8 *)temp_a1 + 0x3C) & 4) {
            func_80223F4C(arg0, var_s0 & 0xFF);
            return;
        }
        var_a0 = 0;
        do {
            temp_v0 = D_8005EA2C + ((s32) (var_a0 << 0x10) >> 0xE);
            temp_v1 = var_a0 + 1;
            temp_fv0 = (((Rec_func_802244AC_temp_v0 *) temp_v0)->m3C) * *(f32 *)0x200190;
            var_a0 = temp_v1;
            (((Rec_func_802244AC_temp_v0 *) temp_v0)->m3C) = temp_fv0;
        } while (temp_v1 < 0xC);
        temp_v0_2 = func_802249B0(temp_a1, 0, *(u16 *)((s8 *)((Rec_func_802244AC_arg0 *) arg0)->m64 + 0x32), var_s0 & 0xFF);
        if (temp_v0_2 == 1) {
            var_s0 = 0;
            goto block_13;
        }
        if (temp_v0_2 != 0) {
            if (temp_v0_2 == 2) {
                var_s0 = 1;
block_13:;
            }
            func_80224240(arg0, var_s0 & 0xFF);
        }
    }
}
