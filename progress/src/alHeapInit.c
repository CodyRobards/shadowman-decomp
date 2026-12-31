/* identical to alHeapInit in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Libultra heap initialisation: aligns the start address up to 16 bytes into heap+0, stores the size
 * at heap+8, clears heap+0xC, and sets the allocation cursor at heap+4 to the aligned base. Called
 * once by init_audio_system over the audio heap block.
 */
void alHeapInit(void *heap, s32 baseAddr, s32 size) {
    s32 alignPadding;

    alignPadding = 0x10 - (baseAddr & 0xF);
    if (alignPadding != 0x10) {
        M2C_FIELD(heap, s32 *, 0) = (s32) (baseAddr + alignPadding);
    } else {
        M2C_FIELD(heap, s32 *, 0) = baseAddr;
    }
    M2C_FIELD(heap, s32 *, 8) = size;
    M2C_FIELD(heap, s32 *, 0xC) = 0;
    M2C_FIELD(heap, s32 *, 4) = (s32) M2C_FIELD(heap, s32 *, 0);
}

