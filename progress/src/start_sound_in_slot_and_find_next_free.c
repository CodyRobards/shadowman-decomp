typedef struct {
    s32 active;
    s16 id;
    u8 unk6;
    s8 unk7;
    u16 unk8;
    u16 unkA;
} SndSlot;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s16 unkC;
    s16 unkE;
    s32 unk10;
} SndInfo;

extern SndSlot gSoundPlayerSlots[];
extern f32 gAudioVolumes;
s16 sndp_alloc_sound(void *, void *);
void sndp_set_sound(void *, s16);
void alSndpSetPitch(void *, s32);
void alSndpSetFXMix(void *, u8);
void alSndpSetPan(void *, u8);
void alSndpSetVol(void *, s16);
void alSndpPlay(void *);

/**
 * Handles a sound-start request (message types 1 and 2 from update_sound_player): allocates the
 * requested sound in the given slot, marks it active, applies its pitch, FX mix, pan and volume
 * (scaled by gAudioVolumes) and plays it. Returns the next free slot after it, or -1 if the 16 slots
 * are exhausted or no slot was given.
 */
s32 start_sound_in_slot_and_find_next_free(void *sndp, SndInfo *soundRequest, s32 slotIndex, s8 startFlag) {
    SndSlot *slot;

    soundRequest->unk4 = 0;
    if (slotIndex == -1) {
        return -1;
    }
    slot = &gSoundPlayerSlots[slotIndex];
    slot->id = sndp_alloc_sound(sndp, (*((void ***)gSoundPlayerSlots - 1))[soundRequest->unkC]);
    if (slot->id >= 0) {
        slot->active = 1;
        slot->unk7 = startFlag;
        slot->unk6 = soundRequest->unk8;
        slot->unk8 = soundRequest->unkC;
        slot->unkA = soundRequest->unkE;
        sndp_set_sound(sndp, slot->id);
        alSndpSetPitch(sndp, soundRequest->unk10);
        alSndpSetFXMix(sndp, soundRequest->unk9);
        alSndpSetPan(sndp, soundRequest->unkA);
        alSndpSetVol(sndp, (s16)(soundRequest->unkE * gAudioVolumes));
        alSndpPlay(sndp);
    }
    slotIndex++;
    slot++;
    while (slotIndex < 16 && slot->active != 0) {
        slotIndex++;
        slot++;
    }
    if (slotIndex >= 16) {
        slotIndex = -1;
    }
    return slotIndex;
}

