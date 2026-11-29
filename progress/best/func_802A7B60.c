/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

extern u32 D_80036E08;
extern u8 D_8007BBD0[];
extern void *D_8007BD6C;

typedef struct { f32 __repair_v[3]; } __repair_vec3;
typedef struct { unsigned char pad_0[36]; float field_24; float field_28; float field_2C; } __repair_record_arg1;
struct __rows___base_D_8007BBD0_24 { struct { char p0[0x18]; s32 m18; char p1c[0x8]; } e[1]; };
void func_802A7B60(s32 arg0, void *arg1) {
    s32 *__base_D_8007BBD0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1f;
    void *temp_v0;
    f32 temp;
    f32 temp2;
    f32 temp3;

    do { do { do { temp_fv0f = (((__repair_record_arg1*)arg1)->field_24) - (*(f32 *)((s8 *)D_8007BD6C + 0x54)); } while (0); } while (0); } while (0);
    temp2 = temp_fv0f * temp_fv0f;
    temp_fv1 = (((__repair_record_arg1*)arg1)->field_2C) - (*(f32 *)((s8 *)D_8007BD6C + 0x5C));
    temp = temp_fv1 * temp_fv1;
    do { temp_fv1f = (((__repair_record_arg1*)arg1)->field_28) - (*(f32 *)((s8 *)D_8007BD6C + 0x58)); } while (0);
    do { temp_fv0 = (*(f32 *)((s8 *)D_8007BD6C + 0x24)); } while (0);
    temp3 = temp_fv0 * temp_fv0;
    if (((temp2 + (temp_fv1f * temp_fv1f) + temp) < temp3) && ((u32) D_80036E08 < 0xAU)) {
        __base_D_8007BBD0 = D_8007BBD0;
        *((D_80036E08 * 0x24) + D_8007BBD0) = 1;
        temp_v0 = (void *) (((D_80036E08 * 0x24)) + (s32) __base_D_8007BBD0);
        (*(__repair_vec3 *) ((s8 *) (temp_v0) + 0xC)) = (*(__repair_vec3 *) ((s8 *) (D_8007BD6C) + 0x54));
        ((((struct __rows___base_D_8007BBD0_24 *)__base_D_8007BBD0)->e[D_80036E08].m18)) = arg0;
        D_80036E08 += 1;
    }
}
