/* identical to alSaveNew in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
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

s32 init_filter();
extern s32 gAlSaveFilterCoeffs1;
extern s32 gAlSaveFilterCoeffs2;

/**
 * Initialise a save filter: init_filter stores the two coefficient tables at +4/+8, clears the pair at
 * +0xC, and records filter order 3 at +0x10; then the filter's +0x14 state word is zeroed and +0x18 is
 * set to 1.
 */
void alSaveNew(void *saveFilter) {
    init_filter(saveFilter, &gAlSaveFilterCoeffs1, &gAlSaveFilterCoeffs2, 3);
    M2C_FIELD(saveFilter, s32 *, 0x14) = 0;
    M2C_FIELD(saveFilter, s32 *, 0x18) = 1;
}

