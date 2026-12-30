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

extern SndSlot D_8004DB48[];
extern f32 gAudioVolumes;
s16 sndp_alloc_sound(void *, void *);
void sndp_set_sound(void *, s16);
void alSndpSetPitch(void *, s32);
void alSndpSetFXMix(void *, u8);
void alSndpSetPan(void *, u8);
void alSndpSetVol(void *, s16);
void alSndpPlay(void *);

s32 start_sound_in_slot_and_find_next_free(void *sndp, SndInfo *info, s32 index, s8 arg3) {
    SndSlot *slot;

    info->unk4 = 0;
    if (index == -1) {
        return -1;
    }
    slot = &D_8004DB48[index];
    slot->id = sndp_alloc_sound(sndp, (*((void ***)D_8004DB48 - 1))[info->unkC]);
    if (slot->id >= 0) {
        slot->active = 1;
        slot->unk7 = arg3;
        slot->unk6 = info->unk8;
        slot->unk8 = info->unkC;
        slot->unkA = info->unkE;
        sndp_set_sound(sndp, slot->id);
        alSndpSetPitch(sndp, info->unk10);
        alSndpSetFXMix(sndp, info->unk9);
        alSndpSetPan(sndp, info->unkA);
        alSndpSetVol(sndp, (s16)(info->unkE * gAudioVolumes));
        alSndpPlay(sndp);
    }
    index++;
    slot++;
    while (index < 16 && slot->active != 0) {
        index++;
        slot++;
    }
    if (index >= 16) {
        index = -1;
    }
    return index;
}

