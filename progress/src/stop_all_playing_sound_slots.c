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

extern M2C_UNK gMusicState;
extern s32 gSoundPlayerSlots;

/**
 * Handles sound-player message 0 (stop all): walks the 16 sound slots (12 bytes apart) and moves any
 * in state 1 (starting/playing) or 6 (set volume, then play) to state 4, which update_sound_player
 * stops and releases. If the music is playing (gMusicState state 1) and not looping (s16 at +0x14 ==
 * 0), it also moves the music to stopping state 3.
 */
void stop_all_playing_sound_slots(void) {
    s32 *slot;
    s32 slotState;
    s32 slotIndex;

    slot = &gSoundPlayerSlots;
    slotIndex = 0;
    do {
        slotState = *slot;
        if ((slotState == 1) || (slotState == 6)) {
            *slot = 4;
        }
        slotIndex += 1;
        slot += 3;
    } while (slotIndex < 0x10);
    if ((M2C_FIELD(&gMusicState, s32 *, 0) == 1) && (M2C_FIELD(&gMusicState, s16 *, 0x14) == 0)) {
        M2C_FIELD(&gMusicState, s32 *, 0) = 3;
    }
}

