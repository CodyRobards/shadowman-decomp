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

s32 stop_sound_voice();
extern char gSlotSoundHandles[];

/* Stops the sound voice held in slot slotIndex (called with slots 0 and 1 by update_actor_slot_input) and clears that slot's entry in gSlotSoundHandles to -1 (no voice). */ void stop_slot_sound(s32 slotIndex) {
    char *handlesBase;
    s32 *handleSlot;

    handlesBase = gSlotSoundHandles;
    handleSlot = (slotIndex * 4) + handlesBase;
    stop_sound_voice(*handleSlot);
    *handleSlot = -1;
}

