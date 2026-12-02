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

M2C_UNK func_8010D6D8(M2C_UNK *, M2C_UNK *, u16 *); /* extern */
M2C_UNK *func_8010D6F8(void *, M2C_UNK *, u16);     /* extern */
s32 func_8010EA2C();                                /* extern */
s32 func_80113AD0();                                /* extern */
extern M2C_UNK D_80033208;
extern M2C_UNK D_80033270;
extern M2C_UNK D_800332F0;
extern M2C_UNK D_80033420;
extern M2C_UNK D_800334E8;
extern M2C_UNK D_800335DC;
extern M2C_UNK D_80033658;
extern M2C_UNK D_800336A8;
extern M2C_UNK D_800336BC;
extern M2C_UNK D_80033700;
extern M2C_UNK D_80033738;
extern void *D_8006A4FC;
extern f32 D_80075590;
extern void *D_8007B1A0;

M2C_UNK *func_8028334C(void *arg0) {
    char sp10[0x50];
    u16 sp60;
    M2C_UNK *var_a1;
    M2C_UNK *var_v0;
    f32 temp_fv0f;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s2_1;
    s32 temp_v1;
    s32 temp_v1_2;
    
    s32 temp_v1_4;
    u32 temp_a0_2;
u32 __repair_phase_temp_a0_2;
    u8 temp_a0;
    void *temp_s1;

    sp60 = 0;
    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        temp_fv0f = *(f32 *)0x214CD4;
        if (!(D_80075590 >= temp_fv0f)) {
            if (temp_fv0f <= M2C_FIELD(D_8006A4FC, f32 *, 0x28)) {
                goto block_4;
            }
            return &D_800336BC;
        }
block_4:
        return &D_800335DC;
    }
    temp_s1 = M2C_FIELD(arg0, void **, 0x120);
    temp_s2 = func_8010EA2C();
    temp_a0_2 = M2C_FIELD(temp_s1, u8 *, 0) + M2C_FIELD(temp_s1, u8 *, 1) + M2C_FIELD(temp_s1, u8 *, 2);
    temp_v1 = func_80113AD0() % temp_a0_2;
    if (*(f32 *)0x214CD8 <= D_80075590) {
        s32 temp_v1_2_a1;
        temp_v1 = temp_s2 & 0xFF;
    temp_v1_2 = temp_v1;
    temp_v1_2_a1 = temp_v1_2;
        switch (temp_v1_2_a1) {                        /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            func_8010D6D8(sp10, &D_80033658, &sp60);
            var_a1 = &D_800336A8;
            goto block_29;
        case 1:                                     /* switch 1 */
            func_8010D6D8(sp10, ((M2C_UNK *) ((u8 *) &D_800332F0 - 0xE8)), &sp60);
            func_8010D6D8(sp10, &D_80033270, &sp60);
            func_8010D6D8(sp10, &D_80033270, &sp60);
            var_a1 = &D_800332F0;
            goto block_29;
        }
    } else {
        temp_a0 = M2C_FIELD(temp_s1, u8 *, 0);
        if ((u32) temp_v1 < temp_a0) {
            temp_v1 = temp_s2 & 0xFF;
            switch (temp_v1) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                func_8010D6D8(sp10, &D_80033658, &sp60);
                func_8010D6D8(sp10, &D_800336A8, &sp60);
                func_8010D6D8(sp10, &D_800336A8, &sp60);
                var_a1 = &D_800336A8;
                goto block_29;
            case 1:                                 /* switch 2 */
                if (M2C_FIELD(D_8007B1A0, u8 *, 0x142) == 0) {
                    __repair_rows: { __repair_rows_: { func_8010D6D8(sp10, &D_80033208, &sp60); }
if (0) goto __repair_rows_; }
if (0) goto __repair_rows;
                    func_8010D6D8(sp10, &D_80033270, &sp60);
                    func_8010D6D8(sp10, &D_80033270, &sp60);
                    func_8010D6D8(sp10, &D_80033270, &sp60);
                    var_a1 = &D_800332F0;
                } else {
                    var_a1 = &D_800334E8;
                }
                goto block_29;
            }
        } else {
            __repair_phase_temp_a0_2 = temp_a0 + M2C_FIELD(temp_s1, u8 *, 1);
            if ((u32) temp_v1 < __repair_phase_temp_a0_2) {
                temp_s2_1 = temp_s2 & 0xFF;
                switch (temp_s2_1) {                /* switch 3; irregular */
                case 0:                             /* switch 3 */
                    var_a1 = &D_800336A8;
                    goto block_28;
                case 1:                             /* switch 3 */
                    var_a1 = &D_80033420;
                    goto block_28;
                }
            } else if ((u32) temp_v1 < (u32) (__repair_phase_temp_a0_2 + M2C_FIELD(temp_s1, u8 *, 2))) {
                var_a1 = &D_80033700;
block_28:
block_29:
                func_8010D6D8(sp10, var_a1, &sp60);
            }
        }
    }
    var_v0 = func_8010D6F8(arg0, sp10, sp60);
    if (var_v0 == NULL) {
        var_v0 = &D_80033738;
    }
    return var_v0;
}
