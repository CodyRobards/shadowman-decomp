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
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 complete_sp_task();
extern char gSpTaskState[];

typedef struct { unsigned char pad[4]; void * value; } __repair_field_4;
void func_80105EB0(void) {
    void *temp_a0;

    temp_a0 = ((__repair_field_4 *)gSpTaskState)->value;
    ((__repair_field_4 *)gSpTaskState)->value = NULL;
    M2C_FIELD(temp_a0, s32 *, 0x10) &= ~2;
    complete_sp_task(temp_a0);
}

