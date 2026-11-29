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

s32 func_8010D6D8();
s32 *func_8010D6F8();
s32 func_8010EA2C();
s32 func_80113AD0();
s32 func_8023A0DC();
extern char D_800314B0[];
extern char D_800314F4[];
extern char D_80031544[];
extern char D_80031594[];
extern char D_800315E4[];
extern char D_80031634[];
extern char D_80031678[];
extern char D_800316C8[];
extern char D_80031730[];
extern char D_800317F0[];
extern char D_80031840[];
extern char D_80031878[];
extern char D_80031878[];
extern char D_80075598[];

#define sp18 (*(s32 *)(sp + 0x18))
#define sp68 (*(f32 *)(sp + 0x68))
#define sp70 (*(s32 *)(sp + 0x70))
#define sp78 (*(u16 *)(sp + 0x78))
s32 *func_80278900(void *arg0) {
    u8 sp[0x70];
    s32 *var_a1;
    s32 *var_v0;
    s32 temp_hi;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s2;
    s32 temp_v1;
    u8 temp_v1_2;
    s32 var_v0_2;
    u32 temp_a0_2;
    u8 temp_a0;
    void *temp_s1;

    sp78 = 0;
    if ((*(u8 *)((s8 *)arg0 + 1)) == 0) {
        return D_800317F0;
    }
    temp_s2 = func_8010EA2C();
    temp_s1 = (*(void **)((s8 *)arg0 + 0x120));
    temp_s0 = (*(u8 *)((s8 *)temp_s1 + 0)) + (*(u8 *)((s8 *)temp_s1 + 1)) + (*(u8 *)((s8 *)temp_s1 + 2));
    temp_hi = func_80113AD0() % temp_s0;
    temp_a0 = (*(u8 *)((s8 *)temp_s1 + 0));
    temp_s0_2 = temp_s2 & 0xFF;
    if ((u32) temp_hi < temp_a0) {
        switch (temp_s0_2) {                        /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            func_8010D6D8(&sp18, D_800314B0, &sp78);
            func_8010D6D8(&sp18, D_800314F4, &sp78);
            func_8010D6D8(&sp18, D_80031544, &sp78);
            func_8010D6D8(&sp18, D_80031634, &sp78);
            func_8010D6D8(&sp18, D_80031594, &sp78);
            func_8010D6D8(&sp18, D_800315E4, &sp78);
            var_a1 = D_800316C8;
            goto block_22;
        case 1:                                     /* switch 1 */
            func_8010D6D8(&sp18, D_800316C8, &sp78);
            func_8023A0DC(0, 0, 0x3F800000, &sp68, D_80075598 + 4);
            if (!(((sp68 * (*(f32 *)((s8 *)arg0 + 4))) + (sp70 * (*(f32 *)((s8 *)arg0 + 0xC)))) < 0.0f)) {
                var_v0_2 = func_80113AD0(&sp18);
                temp_v1 = var_v0_2;
                if (temp_v1 < 0) {
                    var_v0_2 = temp_v1 + 7;
                }
                if ((temp_v1 - ((var_v0_2 >> 3) * 8)) == temp_s0_2) {
                    goto block_12;
                }
            } else {
block_12:
                var_a1 = D_80031730;
                goto block_21;
            }
            break;
        }
    } else {
        temp_a0_2 = temp_a0 + (*(u8 *)((s8 *)temp_s1 + 1));
        if ((u32) temp_hi < temp_a0_2) {
            temp_v1_2 = temp_s2;
            switch (temp_v1_2) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                var_a1 = D_80031678;
                goto block_21;
            case 1:                                 /* switch 2 */
                var_a1 = D_80031678;
                goto block_21;
            }
        } else if ((u32) temp_hi < (u32) (temp_a0_2 + (*(u8 *)((s8 *)temp_s1 + 2)))) {
            var_a1 = D_80031840;
block_21:
block_22:
            func_8010D6D8(&sp18, var_a1, &sp78);
        }
    }
    var_v0 = func_8010D6F8(arg0, &sp18, sp78);
    if (var_v0 == NULL) {
        var_v0 = D_80031878;
    }
    return var_v0;
}
