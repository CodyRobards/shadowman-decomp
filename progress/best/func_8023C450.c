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

extern float D_8002D418;
extern float D_8002D41C;
extern float D_8002D410;
extern float D_8002D414;
extern unsigned short D_8006A4DA;
extern unsigned short D_8006A4D8;
extern unsigned short D_8006A4DC;
extern unsigned short D_8006A4DE;
extern unsigned short D_8006A4D2;
extern unsigned short D_8006A4D4;
extern unsigned short D_8006A4D6;
extern unsigned short D_8006A4E0;
extern unsigned short D_8006A4E2;
extern unsigned short D_8006A4D0;
extern unsigned short D_8006A4E8;
extern unsigned short D_8006A4EA;
extern unsigned short D_8006A4E4;
extern unsigned short D_8006A4E6;
extern unsigned short D_8006A4EC;
extern char D_25D6EC[];
extern s32 D_8002D420;
extern s32 D_8002D424;
extern s32 D_80052778;
extern char D_80058F08[];
extern s32 D_800753E4;

void func_8023C450(void) {
    f32 temp_fv0;
    f32 var_fv0;
    f32 var_fv0_2;
    f32 var_fv0_3;
    f32 var_fv0_4;
    s32 temp_v1_5;
    s32 var_a1;
    s32 var_a2;
    s8 temp_v1;
    s8 temp_v1_2;
    s8 temp_v1_3;
    s8 temp_v1_4;

    var_a2 = 0;
    var_a1 = 0;
    if (D_800753E4 == 2) {
        var_a2 = D_80052778 == (s32) &D_25D6EC;
    }
    temp_v1 = M2C_FIELD((((var_a2 & 0xFF) * 6) + D_80058F08), s8 *, 0x191);
    if (temp_v1 >= 0x1F) {
        var_a1 = 1;
        if (temp_v1 < 0x4B) {
            var_fv0 = (f32) temp_v1 - *(f32 *)0x2025BC;
        } else {
            var_fv0 = *(f32 *)0x2025C0;
        }
        D_8002D418 = var_fv0;
        D_8002D418 = (f32) (D_8002D418 * *(f32 *)0x2025C4);
    }
    temp_v1_2 = M2C_FIELD((((var_a2 & 0xFF) * 6) + D_80058F08), s8 *, 0x191);
    if (temp_v1_2 < -0x1E) {
        var_a1 |= 2;
        if (temp_v1_2 >= -0x4A) {
            var_fv0_2 = (f32) temp_v1_2 + *(f32 *)0x2025C8;
        } else {
            var_fv0_2 = *(f32 *)0x2025CC;
        }
        D_8002D41C = var_fv0_2;
        D_8002D41C = (f32) (D_8002D41C * *(f32 *)0x2025D0);
    }
    temp_v1_3 = M2C_FIELD((((var_a2 & 0xFF) * 6) + D_80058F08), s8 *, 0x190);
    if (temp_v1_3 < -0x1E) {
        var_a1 |= 4;
        if (temp_v1_3 >= -0x4A) {
            var_fv0_3 = (f32) temp_v1_3 + *(f32 *)0x2025D4;
        } else {
            var_fv0_3 = *(f32 *)0x2025D8;
        }
        D_8002D410 = var_fv0_3;
        D_8002D410 = (f32) (D_8002D410 * *(f32 *)0x2025DC);
    }
    temp_v1_4 = M2C_FIELD((((var_a2 & 0xFF) * 6) + D_80058F08), s8 *, 0x190);
    if (temp_v1_4 >= 0x1F) {
        var_a1 |= 8;
        if (temp_v1_4 < 0x4B) {
            var_fv0_4 = (f32) temp_v1_4 - *(f32 *)0x2025E0;
        } else {
            var_fv0_4 = *(f32 *)0x2025E4;
        }
        D_8002D414 = var_fv0_4;
        D_8002D414 = (f32) (D_8002D414 * *(f32 *)0x2025E8);
    }
    if ((D_8006A4DA != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4DA)) {
        var_a1 |= 0x8000;
    }
    if ((D_8006A4D8 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4D8)) {
        var_a1 |= 0x40;
    }
    if ((D_8006A4DC != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4DC)) {
        var_a1 |= 0x400;
    }
    if ((D_8006A4DE != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4DE)) {
        var_a1 |= 0x2000;
    }
    if ((D_8006A4D2 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4D2)) {
        var_a1 |= 0x20;
    }
    if ((D_8006A4D4 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4D4)) {
        var_a1 |= 0x800000;
    }
    if ((D_8006A4D6 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4D6)) {
        var_a1 |= 0x01000000;
    }
    if ((D_8006A4E0 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4E0)) {
        var_a1 |= 0x100;
    }
    if ((D_8006A4E2 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4E2)) {
        var_a1 |= 0x200;
    }
    if ((D_8006A4D0 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4D0)) {
        var_a1 |= 0x80;
    }
    if ((D_8006A4E8 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4E8)) {
        var_a1 |= 0x40000;
    }
    if ((D_8006A4EA != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4EA)) {
        var_a1 |= 0x80000;
    }
    if ((D_8006A4E4 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4E4)) {
        var_a1 |= 0x10000;
    }
    if ((D_8006A4E6 != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4E6)) {
        var_a1 |= 0x20000;
    }
    if ((D_8006A4EC != 0) && (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & D_8006A4EC)) {
        var_a1 |= 0x100000;
    }
    if (M2C_FIELD(((var_a2 * 4) + D_80058F08), s32 *, 0x1A8) & 0x1000) {
        var_a1 |= 0x4000;
    }
    if (D_80052778 != D_25D6EC) {
        temp_fv0 = *(f32 *)0x2025EC;
        D_8002D41C = temp_fv0;
        D_8002D418 = temp_fv0;
        D_8002D414 = temp_fv0;
        D_8002D410 = temp_fv0;
    }
    temp_v1_5 = D_8002D420;
    D_8002D420 = var_a1;
    D_8002D424 = var_a1 ^ (temp_v1_5 & var_a1);
}
