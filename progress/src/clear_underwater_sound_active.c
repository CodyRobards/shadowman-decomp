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

extern UnderwaterSoundState gUnderwaterSound;

/** Clears the active flag of the looping underwater ambience sound.
 *  Called when resetting state to start a level; update_level_music
 *  starts the loop again if the player is underwater. Note this only
 *  clears the flag - it does not stop the voice (surfacing does that). */
void clear_underwater_sound_active(void) {
    gUnderwaterSound.active = 0;
}
