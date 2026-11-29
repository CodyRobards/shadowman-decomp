#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_FIELD_PTR(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
M2C_UNK func_8026FCC4(M2C_UNK32, f32, M2C_UNK32, M2C_UNK32, f32, M2C_UNK32, f32);
f32 func_80272260(void);
M2C_UNK func_802776D8(s32);
extern M2C_UNK D_212078;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007AFC0;
extern M2C_UNK D_8007AFD0;
extern void *D_8007AFF8;
extern M2C_UNK D_8007B008;
extern f32 D_8007B010;
extern f32 D_8007B0A4;
typedef struct { unsigned char pad_0[60]; signed char field_3C; unsigned char pad_3D[3]; unsigned char field_40; unsigned char pad_41[3]; int field_44; int field_48; unsigned char pad_4C[8]; signed char field_54; unsigned char pad_55[23]; float field_6C; unsigned char pad_70[16]; float field_80; } __repair_record_D_8007AFF8;
s32 func_8026F480(u8 arg0, f32 arg1) {
    M2C_UNK *__base_D_80075568;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_a1;
    void **__base_D_8006A4FC;
    __base_D_8006A4FC = &D_8006A4FC;
    if (!(((__repair_record_D_8007AFF8*)D_8007AFF8)->field_48 & 0x1000)) {
        temp_fv0 = ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_6C;
        temp_a1 = ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 | 0x80000000;
        D_8007B0A4 = temp_fv0;
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = temp_a1;
        if (temp_fv0 == 0.0f) {
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32)(temp_a1 & ~0x400);
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_6C = *(f32 *)(f32 *)0x213EE8;
            return 0;
        }
        temp_fs0 = ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_80;
        temp_fv0f = func_80272260();
        if ((arg1 * arg1) < temp_fs0) D_8007B0A4 = *(f32 *)(f32 *)0x213EEC;
        if ((D_8007B0A4 > 0.0f) || (temp_fv0f < M2C_FIELD(&D_8007B008, f32 *, 4)) || (D_8007B010 < temp_fv0f)) {
            func_802776D8(arg0 & 0xFF);
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_3C = 2;
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_6C = *(f32 *)(f32 *)0x213EF0;
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32)(((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 & ~0x400);
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32)(((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 & 0x7FFFFFFF);
            ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_54 = 0xA;
            return 1;
        }
        __base_D_80075568 = &D_80075568;
        M2C_FIELD_PTR(&D_8007AFD0, f32 *, 0) = (f32)M2C_FIELD(__base_D_80075568, f32 *, 0x24);
        M2C_FIELD(&D_8007AFD0, f32 *, 8) = (f32)M2C_FIELD(__base_D_80075568, f32 *, 0x2C);
        M2C_FIELD(&D_8007AFD0, f32 *, 4) = (f32)(M2C_FIELD(__base_D_80075568, f32 *, 0x28) + *(f32 *)(f32 *)0x213EF4);
        M2C_FIELD(&D_8007AFC0, f32 *, 0) = (f32)M2C_FIELD((*__base_D_8006A4FC), f32 *, 0x24);
        __base_D_80075568 = &D_212078;
        M2C_FIELD(&D_8007AFC0, f32 *, 4) = (f32)(M2C_FIELD((*__base_D_8006A4FC), f32 *, 0x28) + M2C_FIELD(((((__repair_record_D_8007AFF8*)D_8007AFF8)->field_40 * 0x6C) + __base_D_80075568), f32 *, 0x30) + *(f32 *)(f32 *)0x213EF8);
        M2C_FIELD(&D_8007AFC0, f32 *, 8) = (f32)M2C_FIELD((*__base_D_8006A4FC), f32 *, 0x2C);
        func_8026FCC4(M2C_FIELD(&D_8007AFC0, f32 *, 0), M2C_FIELD(&D_8007AFC0, f32 *, 4), M2C_FIELD(&D_8007AFC0, f32 *, 8), M2C_FIELD(&D_8007AFD0, f32 *, 0), M2C_FIELD(&D_8007AFD0, f32 *, 4), M2C_FIELD(&D_8007AFD0, f32 *, 8), *(f32 *)(f32 *)0x213EFC);
        return 0;
    }
    return 0;
}
