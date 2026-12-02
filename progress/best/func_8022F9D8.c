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

s32 func_801186D0(s32 *, s32 *, s32, u32, s32); /* extern */
s32 func_8022F7F8(void *);                      /* extern */
s32 func_8022FBA0(s32);                     /* extern */
u32 func_8022FF14(s32);                         /* extern */
s32 func_8022FFB8();                                /* extern */
s32 func_802300F8();                            /* extern */
extern s32 D_20220C;
extern s32 D_80052764;
extern s32 D_80059870;
extern s32 D_8005987C;
extern u16 D_80059880;

void func_8022F9D8(void *arg0) {
    volatile s32 sp18[0x40];
    s32 var_a0;
    s32 temp_s1_2;
    u32 temp_s0;
    
    u32 var_s2;
    void *temp_v1;
    u16 temp;
    s8 *temp2;
    u32 temp3;

    var_s2 = 0;
    temp2 = (s8 *)arg0;
loop_1:
    temp = *(u16 *)(temp2 + 6);
    temp_v1 = D_80059870 + (temp << 5);
    if ((*(s32 *)((s8 *)arg0 + 8)) != 0) {
        (*(s32 *)((s8 *)temp_v1 + 0x1C)) = (s32) D_80052764;
    } else {
        do { do { func_8022F7F8(temp_v1); } while (0); } while (0);
    }
    if (D_8005987C != 0) {
        var_a0 = 0;
        var_a0 = 1;
        if (var_s2 < 0x32U) {
            
        }
        var_s2 += 1;
        func_8022FBA0(var_a0);
        func_802300F8();
        if (var_s2 >= 0x65U) {
            temp_s0 = (D_80059880 << 8) - func_8022FF14(0);
            temp3 = temp_s0 >> 0xA;
            temp_s0 = func_8022FF14(1) >> 0xA;
            temp_s1_2 = temp3 - temp_s0;
            do { do { do { func_801186D0(&sp18, &D_20220C, temp_s1_2, temp_s0, func_8022FFB8()); } while (0); } while (0); } while (0);
        }
        if (D_8005987C != 0) {
            goto loop_1;
        }
    }
}
