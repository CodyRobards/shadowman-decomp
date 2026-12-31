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

M2C_UNK create_thread(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_22B5F0;

/**
 * Creates and starts the channel-control thread via create_thread:
 * entry point is run_channel_control_loop at 0x8022B5F0, passed here
 * as the address of D_22B5F0 (0x0022B5F0, segment bit clear) and kept
 * in that form because it is what the original code materializes.
 * Stack is 0x100 words (2048 bytes), priority 0x77, thread id 9.
 */
void start_channel_control_thread(void) {
    create_thread(&D_22B5F0, 0x100, 0x77, 9);
}
