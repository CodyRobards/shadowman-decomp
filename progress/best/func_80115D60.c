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

M2C_UNK func_80116410(s32, M2C_UNK);                /* extern */
M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern s32 D_80000300;
extern M2C_UNK D_80027720;
extern M2C_UNK *D_80027780;
extern void *D_80027784;
extern M2C_UNK D_800277B0;
extern M2C_UNK D_80027800;
extern M2C_UNK D_80027850;
extern s32 D_A4400000;

void func_80115D60(void) {
    s32 temp_a0;

    func_8011BA20(&D_80027720, 0, 0x60);
    D_80027784 = &D_80027720 + 0x30;
    M2C_FIELD(&D_80027720, s16 *, 0x32) = 1;
    M2C_FIELD(&D_80027720, s16 *, 2) = 1;
    D_80027780 = &D_80027720;
    M2C_FIELD(&D_80027720, s32 *, 0x34) = 0x80000000;
    M2C_FIELD(&D_80027720, s32 *, 4) = 0x80000000;
    if (D_80000300 == 0) {
        M2C_FIELD(&D_80027720, M2C_UNK **, 0x38) = &D_80027800;
    } else if (D_80000300 == 2) {
        M2C_FIELD(&D_80027720, M2C_UNK **, 0x38) = &D_80027850;
    } else {
        M2C_FIELD(&D_80027720, M2C_UNK **, 0x38) = &D_800277B0;
    }
    M2C_FIELD(D_80027784, s16 *, 0) = 0x20;
    temp_a0 = M2C_FIELD(M2C_FIELD(D_80027784, M2C_UNK **, 8), s32 *, 4);
    M2C_FIELD(D_80027784, s32 *, 0xC) = temp_a0;
    if ((u32) *(u32 *)0xA4400010 >= 0xBU) {
        __repair_rows: {

        }
if ((u32) *(u32 *)0xA4400010 >= 0xBU) goto __repair_rows;
    }
    D_A4400000 = 0;
    func_80116410(temp_a0, 0xA4400010);
}
