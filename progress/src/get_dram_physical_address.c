/* Partial candidate from function #85899348443 in project #20; rechecked locally. */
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

s32 func_80118480();                                /* extern */

/**
 * Converts a KSEG0 (0x80000000-0x9FFFFFFF) or KSEG1 (0xA0000000-0xBFFFFFFF) virtual address to its
 * DRAM physical address by masking off the segment bits (& 0x1FFFFFFF). Addresses outside those ranges
 * fall through to the handwritten coprocessor-read helper func_80118480.
 */
s32 get_dram_physical_address(s32 virtualAddress) {

    if (virtualAddress < 0) {
        if ((u32) virtualAddress <= 0x9FFFFFFFU) {
            return virtualAddress & 0x1FFFFFFF;
        }
        goto block_4;
    }
block_4:
    return ((u32) (virtualAddress + 0x60000000) <= 0x1FFFFFFFU) ? virtualAddress & 0x1FFFFFFF : func_80118480();
}

