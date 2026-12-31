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
 * Frees one voice slot of a sound player: if the slot's voice state is 0
 * (idle/stopped, see sndp_sound_state), clears its sound pointer so
 * sndp_alloc_sound can hand the slot out again, and resets the player's
 * current-voice index to -1 when the freed slot was the current voice.
 * A slot still playing (nonzero state) is left alone. Called by the
 * music and sound-player updates when a sound has finished or been stopped.
 */
void sndp_free_sound(ShadowmanSndPlayer *soundPlayer, s16 slotIndex) {
    ShadowmanSndSlot *slot;

    slot = (ShadowmanSndSlot *)((slotIndex * (s32)sizeof(ShadowmanSndSlot)) + (s32)(intptr_t)soundPlayer->slots);
    if (slot->state == 0) {
        slot->sound = NULL;
        if (soundPlayer->currentVoice == slotIndex) {
            soundPlayer->currentVoice = -1;
        }
    }
}
