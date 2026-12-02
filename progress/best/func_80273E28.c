/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s32 func_8023A0DC(f32 arg0, f32 arg1, f32 arg2, void *arg3, void *arg4); /* extern */
s32 func_80273C5C(void);                      /* extern */
s32 func_80276EC0(f32, f32, void *, f32, s16);  /* extern */
extern s32 D_80052770;
extern void *D_8006A4FC;
extern void *D_8007AFDC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x40. */
typedef struct { u8 pad_0[0xC]; f32 fC; f32 f10; f32 f14; } PtrRec_D_8006A4FC;
void func_80273E28(void) {
    f32 sp18[3];
    f32 temp_f23;
    f32 var_f20;
    f32 var_f22;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f29;
    s32 temp_a0;
s32 __repair_result_temp_a0;
    
    void *temp_a1;
    void *temp_v0;

    if (!((*(s32 *)((s8 *)D_8007AFF8 + 0x44)) & 0x10000000)) {
        temp_a1 = (*(s32 **)((s8 *)D_8007AFF8 + 0x10C));
        var_f26 = 0.0f;
        var_f22 = ((PtrRec_D_8006A4FC *) D_8006A4FC)->fC;
        var_f24 = 0.0f;
        var_f29 = ((PtrRec_D_8006A4FC *) D_8006A4FC)->f10;
        var_f20 = ((PtrRec_D_8006A4FC *) D_8006A4FC)->f14;
        __repair_result_temp_a0 = (*(s32 *)((s8 *)temp_a1 + 0x30));
        temp_v0 = ((*(s16 *)((s8 *)temp_a1 + 4)) * 0x38) + __repair_result_temp_a0;
        temp_f23 = (*(f32 *)((s8 *)temp_v0 + 0x24));
        var_f25 = 0.0f;
        do { func_8023A0DC((*(f32 *)((s8 *)temp_v0 + 0xC)), (*(f32 *)((s8 *)temp_v0 + 0x10)), __repair_result_temp_a0, temp_a1, (*(s32 *)((s8 *)temp_v0 + 0x14))); } while (0);
        temp_a0 = 0;
        if ((*(s32 *)((s8 *)&D_80052770 + 4)) > 0) {
            do {
                var_f20 = var_f20 + (sp18[2]);
                var_f20 = var_f20 * temp_f23;
                var_f29 += sp18[1];
                var_f22 = var_f22 + (sp18[0]);
                var_f22 = var_f22 * temp_f23;
                if ((*(u16 *)((s8 *)(*(s32 **)((s8 *)D_8007AFF8 + 0x10C)) + 0x1C)) & 0x20) {
                    var_f29 *= temp_f23;
                }
                var_f26 += var_f22;
                var_f24 += var_f29;
                temp_a0 += 1;
                var_f25 += var_f20;
            } while (temp_a0 < (*(s32 *)((s8 *)&D_80052770 + 4)));
        }
        ((PtrRec_D_8006A4FC *) D_8006A4FC)->fC = var_f22;
        ((PtrRec_D_8006A4FC *) D_8006A4FC)->f10 = var_f29;
        ((PtrRec_D_8006A4FC *) D_8006A4FC)->f14 = var_f20;
        if (!((*(s32 *)((s8 *)D_8007AFF8 + 0x44)) & 0x100000)) {
            { func_80276EC0(var_f26, var_f24, D_8007AFF8, var_f25, (*(s16 *)((s8 *)(*(s32 **)((s8 *)D_8007AFF8 + 0x10C)) + 0x1C))); }
            return;
        }
        (*(f32 *)((s8 *)D_8007AFDC + 0x1C)) = var_f26;
        (*(f32 *)((s8 *)D_8007AFDC + 0x20)) = var_f24;
        (*(f32 *)((s8 *)D_8007AFDC + 0x24)) = var_f25;
        do { func_80273C5C(); } while (0);
    }
}
