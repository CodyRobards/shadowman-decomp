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

s32 func_80113F50();
s32 func_80113FD8();
s32 func_80114000();
s32 func_80114094();
s32 func_801141E0();
s32 func_801144F0();
s32 func_80114878();
s32 func_80116D80();
s32 func_80116EB0();
s32 func_80116FE0();
u32 func_80222088();
u32 func_802221C4();
s32 osCreateMesgQueue();
extern char D_80058F08[];
extern char D_80058F34[];

void func_80222258(void) {
    void *sp10;
    s32 *temp_s1;
    s32 *temp_s2;
    s32 temp_a0;
    u32 var_s0;
    void *temp_s0;

    osCreateMesgQueue(D_80058F08, D_80058F08 + 0x18, 1);
    func_80116FE0(5, D_80058F08, 0);
    func_801141E0(D_80058F08, D_80058F08 + 0x17C, D_80058F08 + 0x1C);
    func_80114000(D_80058F08);
    do {

    } while (func_80116D80(D_80058F08, NULL, 0) == -1);
    func_80114094(D_80058F34);
    temp_s1 = D_80058F34 - 0x2C;
    temp_s0 = D_80058F34 + 0x80;
    func_80114878(temp_s1, temp_s0, 0);
    func_801144F0(temp_s0);
    func_801144F0(temp_s0);
    func_801144F0(temp_s0);
    func_801144F0(temp_s0);
    temp_s2 = temp_s1 + 0x114;
loop_3:
loop_4:
    func_80116D80(temp_s2, &sp10, 1);
    var_s0 = M2C_FIELD(sp10, u32 *, 0);
    if (var_s0 != 2) {
        if (var_s0 < 3U) {
            if (var_s0 != 1) {

            } else {
                func_80114000(temp_s1);
                func_80116D80(temp_s1, NULL, 1);
                func_80114094(temp_s2 - 0xE8);
            }
        } else if (var_s0 != 3) {
            if (var_s0 != 4) {

            } else {
                var_s0 = func_802221C4(M2C_FIELD(sp10, s32 *, 8));
            }
        } else {
            var_s0 = func_80222088(M2C_FIELD(sp10, s32 *, 8));
        }
    } else {
        func_80113F50(temp_s1);
        func_80116D80(temp_s1, NULL, 1);
        func_80113FD8(temp_s2 - 0xF8);
    }
    temp_a0 = M2C_FIELD(sp10, s32 *, 4);
    if (temp_a0 == 0) {
        goto loop_3;
    }
    func_80116EB0(temp_a0, var_s0, 0);
    goto loop_4;
}
