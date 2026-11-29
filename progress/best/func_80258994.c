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

s32 func_80109918(void *, s32, s32);        /* extern */
s32 func_80109A1C(s32);                         /* extern */
s32 func_8023B630(void *, void *, void *);      /* extern */
extern f32 D_80074BC0;
extern void *D_80075510;

typedef struct { unsigned char pad_0[24]; float field_18; unsigned char pad_1C[80]; void * field_6C; unsigned char pad_70[10]; short field_7A; } __repair_record_temp_s1;
void func_80258994(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_s2;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = (*(void **)((s8 *)arg0 + 8));
    temp_s0 = ((__repair_record_temp_s1*)temp_s1)->field_6C;
    temp_s2 = (*(s32 *)((s8 *)temp_s0 + 0));
    switch (temp_s2) {                              /* irregular */
    case 0:
        {
            f32 temp_f0 = (f32) ((__repair_record_temp_s1*)temp_s1)->field_18;
            (*(volatile s32 *)((s8 *)temp_s0 + 0)) = 1;
            (*(volatile f32 *)((s8 *)temp_s0 + 4)) = temp_f0;
        }
        ((__repair_record_temp_s1*)temp_s1)->field_7A = 0;
        return;
    case 1:
        if (((__repair_record_temp_s1*)temp_s1)->field_7A == temp_s2) {
            void *gp = D_80075510;
            (*(f32 *)((s8 *)temp_s0 + 8)) = 0.0f;
            (*(s32 *)((s8 *)temp_s0 + 0)) = 2;
            ((__repair_record_temp_s1*)temp_s1)->field_7A = 0;
            (*(s16 *)((s8 *)gp + 0x16)) = 2;
            (*(s32 *)((s8 *)temp_s0 + 0x10)) = func_80109918(temp_s1 + 0x24, 0x7F, 0x17B);
            return;
        }
        return;
    case 2:
        temp_fv0 = (*(f32 *)((s8 *)temp_s0 + 8)) + (D_80074BC0 * *(f32 *)0x203830);
        temp_fv0f = *(f32 *)0x203834;
        (*(f32 *)((s8 *)temp_s0 + 8)) = temp_fv0;
        if (temp_fv0f <= temp_fv0) {
            (*(f32 *)((s8 *)temp_s0 + 8)) = temp_fv0f;
            (*(s32 *)((s8 *)temp_s0 + 0)) = 0;
            func_80109A1C((*(s32 *)((s8 *)temp_s0 + 0x10)));
        }
        (*(s16 *)((s8 *)D_80075510 + 0x16)) = (s16) temp_s2;
        ((__repair_record_temp_s1*)temp_s1)->field_18 = (f32) ((*(f32 *)((s8 *)temp_s0 + 4)) + (*(f32 *)((s8 *)temp_s0 + 8)));
        func_8023B630(temp_s1 + 0x18, temp_s1 + 0x34, temp_s1 + 0x24);
        break;
    }
}
