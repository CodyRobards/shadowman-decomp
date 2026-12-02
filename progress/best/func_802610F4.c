#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern s32 D_8002D490;
extern s32 D_8002E0A0;
extern s32 D_80030C58;
extern s32 D_80030C5C;
extern s32 D_8005EA0C;
extern s32 D_8005EA14;
extern s32 D_8005EA0C;
extern s32 D_80074CF8;
extern s8 D_800755D9;
void func_8023934C();
void func_80239774();
void func_80260F00();
s32 func_802D0B28();

void func_802610F4(s32 arg0) {
    s32 *__base_D_80030C5C;
    s32 *__base_D_80030C58;
    __typeof__(D_80074CF8) mode;
    s32 *p;
    s32 s5;
    s32 idx;
    s5 = D_8005EA0C;
    if (func_802D0B28(D_8005EA14, arg0, 0) != 0) {
         idx = arg0 * 4; 
        __base_D_80030C58 = &D_80030C58;
        loop_goto_2:
        {
 func_8023934C(*(s32 *)((u8 *)(idx * 1 + (int)(*__base_D_80030C58))));
        }
        if (0)
        {
            goto loop_goto_2;
        }
        func_8023934C(D_8002E0A0);
        do { __base_D_80030C5C = &D_80030C5C;
 func_8023934C(*(s32 *)((u8 *)(*__base_D_80030C5C) + idx)); } while (0);
        func_8023934C(D_8002D490);
        func_80260F00();
        loop_goto_1:
        {
 do { mode = D_80074CF8; } while (0);
        }
        if (0)
        {
            goto loop_goto_1;
        }
        if (mode != -1) {
            do { p = &D_80074CF8; } while (0);
            do {
                do { idx = *p * 4; } while (0);
                if (func_802D0B28(D_8005EA14, *p, 0) != 0) {
                    do { func_8023934C(*(s32 *)((u8 *)(*__base_D_80030C58) + idx)); } while (0);
                    do { func_8023934C(*(s32 *)((u8 *)(*__base_D_80030C5C) + idx)); } while (0);
                  { s32 *__fence_p; do { do { do { do { __fence_p = p; } while (0); } while (0); } while (0); } while (0); __fence_p++; }
                } else {
                    do { func_80239774(*(s32 *)((u8 *)(*__base_D_80030C58) + idx)); } while (0);
                    do { func_80239774(*(s32 *)((u8 *)(*__base_D_80030C5C) + idx)); } while (0);
                  { s32 *__fence_p; do { do { do { do { __fence_p = p; } while (0); } while (0); } while (0); } while (0); __fence_p++; }
                }
            } while (*p != -1);
        }
        if (func_802D0B28(D_8005EA14, s5, 0) == 0) {
            func_802D0B28(D_8005EA14, (s32) D_800755D9, 0);
        }
    }
}
