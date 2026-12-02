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

s32 func_8021DD0C();
s32 func_8023A1D0();
s32 func_8023CA10();
s32 func_8023CD3C();
extern char D_212078[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;

typedef struct { unsigned char pad_0[100]; int field_64; unsigned char pad_68[24]; int field_80; } __repair_record_D_8006A4FC;
typedef struct {
    char pad0[0x10C];
    void *m10C;
} Rec_func_8026F6BC_D_8007AFF8;
typedef struct {
    char pad0[0x48];
    s32 m48;
} Rec_func_8026F6BC_temp_s0_2;

void func_8026F6BC(s32 arg0) {
    void *p8006A4FC;
    char *__base_D_212078;
    s32 temp_v0;
    void *temp_s0;
    void *temp_s0_2;
    s32 temp;
    void *p8006A4FC3;

    __base_D_212078 = D_212078;
    temp = (arg0 & 0xFF) * 0x6C;
    temp_s0 = temp + __base_D_212078;
    do {
        p8006A4FC = D_8006A4FC;
        ((__repair_record_D_8006A4FC*)p8006A4FC)->field_64 = func_8023A1D0(M2C_FIELD(temp_s0, const s32 *, 0x4C), M2C_FIELD(temp_s0, const s16 *, 0x50));
    } while (0);
    p8006A4FC = D_8006A4FC;
    ((__repair_record_D_8006A4FC*)p8006A4FC)->field_80 = func_8021DD0C(M2C_FIELD(temp_s0, const s32 *, 0x4C), M2C_FIELD(temp_s0, const s16 *, 0x52));
    {
      temp_s0_2 = (((Rec_func_8026F6BC_D_8007AFF8 *) D_8007AFF8)->m10C);
    }
    p8006A4FC = D_8006A4FC;
    temp_v0 = func_8023CA10(M2C_FIELD(temp_s0, const s32 *, 0x4C), M2C_FIELD(temp_s0, const s16 *, 0x64), p8006A4FC);
    (((Rec_func_8026F6BC_temp_s0_2 *) temp_s0_2)->m48) = temp_v0;
    p8006A4FC3 = D_8006A4FC;
    func_8023CD3C(temp_v0, ((__repair_record_D_8006A4FC*)p8006A4FC3)->field_64);
}
