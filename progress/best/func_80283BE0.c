/* machine draft (m2c) for ido-5.3 -g -mips2 -G 0 -non_shared -Xcpluscomm -Wab,-r4300_mul, tried by autopilot */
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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
s32 func_8026F8FC();                                /* extern */
M2C_UNK func_80270E5C();                            /* extern */
M2C_UNK func_80272260();                            /* extern */
M2C_UNK func_80273BCC();                            /* extern */
M2C_UNK func_80273E28();                            /* extern */
extern void *D_8007AFF8;

void func_80283BE0(void) {
    func_80273BCC();
    func_80270E5C();
    if (func_8026F8FC() & 0xFF) {
        func_80272260();
        if ((u8) M2C_FIELD(D_8007AFF8, u8 *, 0x3B) < 0x1BU) {
            return;
        }
        func_80273E28();
    }
}
