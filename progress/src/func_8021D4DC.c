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

M2C_UNK receiveMessage(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern s32 D_8002C1B8;
extern s8 gCurrentViewChanged;
extern M2C_UNK gRspTaskDoneQueue;

void func_8021D4DC(void) {
    s32 temp_v0;

    if (D_8002C1B8 != 0) {
        do {
            receiveMessage(&gRspTaskDoneQueue, 0, 1);
            temp_v0 = D_8002C1B8 - 1;
            D_8002C1B8 = temp_v0;
        } while (temp_v0 != 0);
    }
    gCurrentViewChanged = 0;
}

