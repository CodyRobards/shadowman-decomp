#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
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

s32 func_80109918(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK func_8027003C();                            /* extern */
M2C_UNK func_8027006C();                            /* extern */
M2C_UNK func_8027206C(M2C_UNK, M2C_UNK);            /* extern */
extern s32 D_8006A4FC;
extern void *D_8007AFF8;

typedef struct { unsigned char pad_0[64]; unsigned char field_40; unsigned char pad_41[3]; int field_44; int field_48; unsigned char pad_4C[14]; unsigned short field_5A; unsigned char pad_5C[52]; short field_90; unsigned char pad_92[18]; unsigned short field_A4; unsigned char pad_A6[98]; int field_108; } __repair_record_D_8007AFF8;
void func_80288E2C(void) {
    func_8027003C();
    func_8027206C(0xE, 0x64);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_90 = 0;
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32) (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 | 0x22088);
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_108 = func_80109918(D_8006A4FC + 0x24, 0x7F, -1);
    if (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_40 == 0x23) {
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_90 = 1;
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32) (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 | 0x10000);
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_A4 = (u16) ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_5A;
    }
    ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_48 = (s32) (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_48 | 0x10);
    func_8027006C();
}

