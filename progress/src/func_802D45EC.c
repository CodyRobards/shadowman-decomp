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

void *func_802D45EC(void *arg0) {
    gCurrentTextEntryIndex = M2C_FIELD(arg0, s32 *, 4);
    load_wave_bank_for_text_entry(D_80045B60, (M2C_FIELD(arg0, s32 *, 4) * 0x18) + gTextEntries);
    return arg0 + 8;
}

