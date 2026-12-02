typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, M2C_UNK *, void *, f32);
M2C_UNK func_80240418(f32 *, f32 *, f32, M2C_UNK);
M2C_UNK func_80273868();
M2C_UNK func_80273898();
f32 func_802738C8(f32, f32, f32, f32, f32);
M2C_UNK func_80273FB8(void);
s32 func_80276148();
extern M2C_UNK D_212078;
extern s32 D_800311F0;
extern void *D_8006A4FC;
extern M2C_UNK D_8006A510;
extern s32 D_8006A588;
extern f32 D_8007AFE4;
extern void *D_8007AFF8;
extern u16 D_8007B0A2;

typedef struct { u8 pad_0[0xC]; M2C_UNK32 fC; M2C_UNK32 f10; M2C_UNK32 f14; u8 pad_18[0xC]; f32 f24; f32 f28; f32 f2C; } PtrRec_D_8006A4FC;
void func_80276EC0(f32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    M2C_UNK *__base_D_8006A510;
    M2C_UNK *__base_D_212078;
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fv1;
    f32 temp_fv1f;
    void *temp_a1;
    u8 pad[16];

    if (0) pad[0] = 0;
    M2C_FIELD(D_8007AFF8, s8 *, 0x39) = 0;
    M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & ~8);
    if ((M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000000) || (arg3 & 0x20)) {
        func_80273868();
    }
    ((PtrRec_D_8006A4FC *) D_8006A4FC)->f24 = (f32) (((PtrRec_D_8006A4FC *) D_8006A4FC)->f24 + arg0);
    ((PtrRec_D_8006A4FC *) D_8006A4FC)->f2C = (f32) (((PtrRec_D_8006A4FC *) D_8006A4FC)->f2C + arg2);
    if (arg3 & 0x20) {
        ((PtrRec_D_8006A4FC *) D_8006A4FC)->f28 = (f32) (((PtrRec_D_8006A4FC *) D_8006A4FC)->f28 + arg1);
        goto block_28;
    }
    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000000)) {
        if ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) != *(f32 *)0x2142AC) {
            M2C_FIELD(D_8007AFF8, u8 *, 0x3E) = 0x14;
        } else {
            M2C_FIELD(D_8007AFF8, u8 *, 0x3E) = 0x28;
        }
        temp_fv1f = func_802738C8(((PtrRec_D_8006A4FC *) D_8006A4FC)->f24, ((PtrRec_D_8006A4FC *) D_8006A4FC)->f28, ((PtrRec_D_8006A4FC *) D_8006A4FC)->f2C, arg0, arg2);
        __base_D_8006A510 = &D_8006A510;
        if (M2C_FIELD(__base_D_8006A510, s32 *, 0x78) == 1) {
            if ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) == *(f32 *)0x2142B0) {
                M2C_FIELD(D_8007AFF8, f32 *, 0xD8) = (f32) M2C_FIELD(__base_D_8006A510, f32 *, 0x84);
                M2C_FIELD(D_8007AFF8, s32 *, 0xDC) = (s32) (M2C_FIELD(M2C_FIELD(__base_D_8006A510, void **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(__base_D_8006A510, void **, 0x90), u16 *, 8) * 0x10));
                M2C_FIELD(D_8007AFF8, s16 *, 0xE0) = (s16) M2C_FIELD(M2C_FIELD(__base_D_8006A510, void **, 0x90), u8 *, 2);
            }
        } else {
            M2C_FIELD(D_8007AFF8, s32 *, 0xDC) = 0;
        }
        temp_fa1 = ((PtrRec_D_8006A4FC *) D_8006A4FC)->f28 + arg1;
        ((PtrRec_D_8006A4FC *) D_8006A4FC)->f28 = temp_fa1;
        if ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) == *(f32 *)0x2142B4) {
            temp_fv1 = fabsf(temp_fa1 - temp_fv1f);
            if (temp_fv1 != 0.0f) {
                if (temp_fv1 <= D_8007AFE4) {
                    ((PtrRec_D_8006A4FC *) D_8006A4FC)->f28 = temp_fv1f;
                }
            }
        }
        if ((fabs((f64) (((PtrRec_D_8006A4FC *) D_8006A4FC)->f28 - temp_fv1f)) > (f64) D_8007AFE4) || (M2C_FIELD(D_8007AFF8, f32 *, 0x8C) < *(f32 *)0x2142B8)) {
            M2C_FIELD(D_8007AFF8, s8 *, 0x39) = 1;
            func_80273898();
            ((PtrRec_D_8006A4FC *) D_8006A4FC)->fC = 0;
            ((PtrRec_D_8006A4FC *) D_8006A4FC)->f14 = 0;
            ((PtrRec_D_8006A4FC *) D_8006A4FC)->f10 = 0;
            if ((M2C_FIELD(D_8007AFF8, s16 *, 0x5A) > 0) && (M2C_FIELD(D_8007AFF8, s8 *, 0x4C) == 0) && (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000)) {
                if ((u32) (func_80276148() & 0xFFFF) >= 6U) {
                    M2C_FIELD(D_8007AFF8, u16 *, 0x22) = (u16) D_8007B0A2;
                    M2C_FIELD(D_8007AFF8, u16 *, 0x18) = (u16) D_8007B0A2;
                    M2C_FIELD(D_8007AFF8, s8 *, 0x4F) = 4;
                }
                M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) | 8);
                M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x400000);
                func_80273FB8();
            }
        } else {
            goto block_28;
        }
    } else {
block_28:
        sp18[0] = ((PtrRec_D_8006A4FC *) D_8006A4FC)->f24;
        sp18[2] = ((PtrRec_D_8006A4FC *) D_8006A4FC)->f2C;
        __base_D_212078 = &D_212078;
        sp18[1] = M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + __base_D_212078), f32 *, 0x38) + ((PtrRec_D_8006A4FC *) D_8006A4FC)->f28;
        temp_fs0 = (f32) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + __base_D_212078), u8 *, 0x3C);
        temp_a1 = D_8006A4FC + 0x34;
        func_8023A0DC(0, 0, __base_D_212078, temp_a1, temp_fs0);
        D_800311F0 = 1;
        sp28[0] += sp18[0];
        sp28[1] += sp18[1];
        sp28[2] += sp18[2];
        func_80240418(sp18, sp28, temp_fs0, 1);
        D_800311F0 = 0;
        if ((D_8006A588 == 1) && (M2C_FIELD(D_8007AFF8, u8 *, 0x40) != 0x24)) {
            if (M2C_FIELD(D_8007AFF8, u8 *, 0x38) != 0xB) {
                M2C_FIELD(D_8007AFF8, s8 *, 0x39) = (s8) D_8006A588;
                func_80273898();
                ((PtrRec_D_8006A4FC *) D_8006A4FC)->fC = 0;
                ((PtrRec_D_8006A4FC *) D_8006A4FC)->f14 = 0;
                ((PtrRec_D_8006A4FC *) D_8006A4FC)->f10 = 0;
                if ((M2C_FIELD(D_8007AFF8, s16 *, 0x5A) > 0) && (M2C_FIELD(D_8007AFF8, s8 *, 0x4C) == 0) && (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000)) {
                    if ((u32) (func_80276148() & 0xFFFF) >= 6U) {
                        M2C_FIELD(D_8007AFF8, u16 *, 0x22) = (u16) D_8007B0A2;
                        M2C_FIELD(D_8007AFF8, u16 *, 0x18) = (u16) D_8007B0A2;
                        M2C_FIELD(D_8007AFF8, s8 *, 0x4F) = 4;
                    }
                    M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x400000);
                    M2C_FIELD(D_8007AFF8, s8 *, 0x4C) = 5;
                    func_80273FB8();
                }
            } else {
                goto block_39;
            }
        } else {
block_39:
            if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x20000000) && !(arg3 & 0x20) && ((f32) M2C_FIELD(D_8007AFF8, u8 *, 0x3E) == *(f32 *)0x2142BC)) {
                func_80273868();
            }
        }
    }
}
