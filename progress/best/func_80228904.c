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

M2C_UNK func_8021FDEC(M2C_UNK, M2C_UNK, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_802255C0();                            /* extern */
s32 func_80229F98();                                /* extern */
M2C_UNK func_8022AD94(s32);                         /* extern */
s32 func_8022DEA0();                                /* extern */
M2C_UNK func_8022DEB0();                            /* extern */
M2C_UNK func_8022F084();                            /* extern */
M2C_UNK func_8022FE7C(s32);                         /* extern */
M2C_UNK func_8023040C(M2C_UNK);                     /* extern */
M2C_UNK func_80230DF8(M2C_UNK);                     /* extern */
extern s16 D_8002C110;
extern s16 D_8002C112;
extern s32 D_8002C11C;
extern s8 D_8002C1BC;
extern s32 D_8002D420;
extern s32 D_8002D424;
extern s32 D_80052778;
extern void *D_8005387C;
extern M2C_UNK D_80059540;
extern s32 D_80059644;
extern s32 D_80059648;
extern s32 D_80059668;
extern M2C_UNK D_8007DB68;

void func_80228904(void) {
    void *temp_v0;

    func_80230DF8(0x10);
    func_8022F084();
    temp_v0 = D_8005387C + 8;
    M2C_FIELD(D_8005387C, s32 *, 0) = 0xD9FFFFFF;
    M2C_FIELD(D_8005387C, s32 *, 4) = 0x200404;
    D_8005387C = temp_v0;
    M2C_FIELD(D_8005387C, s32 *, 8) = 0xE200001C;
    M2C_FIELD(temp_v0, s32 *, 4) = 0x0F0A4000;
    D_8005387C = temp_v0 + 8;
    func_8021FDEC(0, 0, D_8002C110, D_8002C112, D_8002C11C, 0, 0, 2, (s32) M2C_FIELD(&D_80059540, u8 *, 0x50), (s32) M2C_FIELD(&D_80059540, u8 *, 0x50), (s32) M2C_FIELD(&D_80059540, u8 *, 0x50), 0xFF);
    if (!(func_8022DEA0() & 0xFF)) {
        if (M2C_FIELD(&D_8007DB68, s32 *, 0xC) & 0x7F00) {
            D_8002D420 = -1;
            D_8002D424 = 0;
            D_8002C1BC = 1;
            D_80052778 = D_80059668;
            func_802255C0();
            func_8022AD94(D_80059648);
            func_8022FE7C(D_80059644);
            func_8023040C(1);
        } else if (func_80229F98() == 0) {
            M2C_FIELD(&D_8007DB68, s32 *, 0xC) = (s32) ((M2C_FIELD(&D_8007DB68, s32 *, 0xC) & ~0x7F00) | 0x100);
        }
    }
    func_8022DEB0();
}
