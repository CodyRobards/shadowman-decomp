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

/* One of the 16 sound-player slots (gSoundPlayerSlots): state 1 = playing,
 * 6 = ready to (re)start at the stored volume on the next player tick.
 * tag is the client-chosen byte copied from the start request, used to
 * find this sound again for a volume retune. */
typedef struct {
    s32 active;
    s16 id;
    u8 tag;
    s8 unk7;
    u16 unk8;
    u16 volume;
} SndSlot;

/* Sound-start/retune request carried by the audio message queue:
 * word at +4 is cleared here (and set to 5 when this delegates to
 * start_sound_in_slot_and_find_next_free), tag identifies the sound,
 * soundIndex != -1 selects a sound definition to start, volume is the
 * unscaled volume (start_sound... scales it by gAudioVolumes). */
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 tag;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s16 soundIndex;
    u16 volume;
    s32 unk10;
} SndInfo;

extern SndSlot gSoundPlayerSlots[];
s32 start_sound_in_slot_and_find_next_free(void *, SndInfo *, s32, s8);

/**
 * Handles the type-6 sound message from update_sound_player. Searches
 * the 16 slots for a playing/ready one (state 1 or 6) with the
 * request's tag; on a match it marks the slot ready (state 6) with the
 * request's volume so the next player tick reapplies it, and returns
 * the first-free slot unchanged. If nothing matches and the request
 * names a sound (soundIndex != -1), it stamps the request word at +4
 * with 5 and delegates to start_sound_in_slot_and_find_next_free.
 */
s32 find_and_retune_playing_sound(void *soundPlayer, SndInfo *soundRequest, s32 freeSlot) {
    SndSlot *slot = gSoundPlayerSlots;
    s32 slotIndex = 0;

    soundRequest->unk4 = 0;
    for (;;) {
        s32 slotState = slot->active;

        if (slotState == 1 || slotState == 6) {
            if (slot->tag == soundRequest->tag) {
                slot->active = 6;
                slot->volume = soundRequest->volume;
                return freeSlot;
            }
        }
        slotIndex++;
        slot++;
        if (slotIndex >= 16) {
            break;
        }
    }
    if (soundRequest->soundIndex != -1) {
        soundRequest->unk4 = 5;
        return start_sound_in_slot_and_find_next_free(soundPlayer, soundRequest, freeSlot, 1);
    }
    return freeSlot;
}
