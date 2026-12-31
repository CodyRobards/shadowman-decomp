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

s32 play_sound();
extern s32 gSlotSoundHandles[];
extern char gCameraPos[];

/**
 * Starts the given actor slot's sound (id 0x1DF) at the camera position if
 * it is not already playing. The per-slot handle in gSlotSoundHandles is
 * -1 when the sound is stopped (see stop_slot_sound, which clears it);
 * update_actor_slot_input calls this while the slot's D-pad button is held
 * for an actor of type 7.
 */
void start_slot_sound(s32 slotIndex) {
    if (gSlotSoundHandles[slotIndex] == -1) {
        gSlotSoundHandles[slotIndex] = play_sound(0x1DF, gCameraPos, 0);
    }
}
