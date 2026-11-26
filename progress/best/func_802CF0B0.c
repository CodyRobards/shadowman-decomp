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

extern short D_8007551C;
extern int D_80045680;
extern float D_80045684;
extern float D_80045688;
extern short D_8007551A;
extern int D_80075548;
s32 func_8023DF7C();
s32 func_80266BA4();
extern char D_2C1034[];
extern s32 D_8002D424;
extern s32 D_80030C58;
extern s32 D_80045678;
extern s32 D_8004567C;
extern s32 D_8005EA0C;
extern void *D_80075510;
extern char D_80075518[];
extern char D_80075568[];
extern s32 D_800755F8;
extern u8 D_8007DB98;

void func_802CF0B0(void) {
    s32 var_a2;
    s32 var_v0;

    if ((D_8002D424 & 0x200) && (D_8007DB98 == 0) && (D_8007551C != 0x82)) {
        D_80045678 = 0;
        if (D_800755F8 == 0) {
            D_80045680 = 0;
            D_80045684 = *(f32 *)(f32 *)0x218864;
            D_80045688 = *(f32 *)(f32 *)0x218868;
            D_8004567C = 0x1F7;
            func_80266BA4(*(s32 *)*(s32 *)((D_8005EA0C * 4) + D_80030C58), 2, D_2C1034);
        }
        if (D_80045678 != 0) {
            func_8023DF7C(D_80075568, D_80075518, 0x82, 0xA, 0x28, 2);
            D_8007551A = -1;
            M2C_FIELD(D_80075510, s16 *, 0x16) = 1;
            return;
        }
        if (M2C_FIELD(((D_8007551C * 0x38) + D_80075548), u16 *, 4) & 4) {
            var_a2 = 0xC5;
            var_v0 = 0x14;
        } else {
            var_a2 = 0x103;
            var_v0 = 0x1E;
        }
        func_8023DF7C(D_80075568, D_80075518, var_a2, 0xA, var_v0, 1);
    }
}
