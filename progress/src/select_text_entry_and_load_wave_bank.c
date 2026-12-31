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

s32 load_wave_bank_for_text_entry();
extern s32 D_80045B60;
extern s32 gCurrentTextEntryIndex;
extern char gTextEntries[];

/**
 * Publishes the text-entry index stored at header+4 as gCurrentTextEntryIndex, loads the WAVE sound
 * bank for that 24-byte gTextEntries slot, and returns a pointer just past the 8-byte header to the
 * entry payload. The first load argument D_80045B60 is ignored by the callee. Called through a pointer
 * table, so it has no direct callers.
 */
void *select_text_entry_and_load_wave_bank(void *textEntryHeader) {
    gCurrentTextEntryIndex = M2C_FIELD(textEntryHeader, s32 *, 4);
    load_wave_bank_for_text_entry(D_80045B60, (M2C_FIELD(textEntryHeader, s32 *, 4) * 0x18) + gTextEntries);
    return textEntryHeader + 8;
}

