typedef struct {
    s32 active;
    s16 id;
    u8 unk6;
    u8 unk7;
    u16 unk8;
    s16 unkA;
} SndSlot;

typedef struct {
    u8 player[0x5C];
    SndSlot slots[16];
} SndState;

typedef struct {
    u8 pad[8];
    void *unk8;
} SndGlob;

extern SndState gSoundPlayer;
extern SndGlob gMusicState;
extern volatile u8 D_8004DAD4;
extern f32 gAudioVolumes;
extern u8 gAudioMesgQueue[];
void update_music(void);
void sndp_set_sound(void *, s16);
s32 sndp_sound_state(void *);
void sndp_free_sound(void *, s16);
void alSndpSetVol(void *, s16);
void alSndpPlay(void *);
void alSndpStop(void *);
s32 receive_message(void *, void *, s32);
void stop_all_playing_sound_slots(void *);
void queue_music_track(void *);
void stop_playing_sound_by_tag(void *, void *);
s32 find_and_retune_playing_sound(void *, void *, s32);
s32 start_sound_in_slot_and_find_next_free(void *, void *, s32, s8);

/**
 * Advances all 16 sound slots through their state machine (set volume and play when ready, stop then
 * release, release when finished), tracking the first free slot, then drains the sound message queue
 * dispatching start, music, and slot-allocation requests.
 */
void update_sound_player(void) {
    s32 *message;
    s32 freeSlot;
    s32 slotIndex;
    s32 soundState;
    u8 counter_tmp;
    SndSlot *soundSlot;
    void *soundPlayer;

    soundPlayer = &gSoundPlayer;
    update_music();
    freeSlot = -1;
    soundSlot = gSoundPlayer.slots;
    for (slotIndex = 0; slotIndex < 16; slotIndex++, soundSlot++) {
        switch (soundSlot->active) {
        case 2:
            sndp_set_sound(soundPlayer, soundSlot->id);
            if (sndp_sound_state(soundPlayer) == 0) {
                sndp_free_sound(soundPlayer, soundSlot->id);
                counter_tmp = D_8004DAD4;
                soundSlot->active = 0;
                counter_tmp++;
                D_8004DAD4 = counter_tmp;
            }
            break;
        case 6:
            soundSlot->active = 1;
            sndp_set_sound(soundPlayer, soundSlot->id);
            alSndpSetVol(soundPlayer, (s16)(soundSlot->unkA * gAudioVolumes));
            /* fall through */
        case 1:
            sndp_set_sound(soundPlayer, soundSlot->id);
            if (sndp_sound_state(soundPlayer) == 0) {
                if (soundSlot->unk7 != 0) {
                    alSndpPlay(soundPlayer);
                } else {
                    sndp_free_sound(soundPlayer, soundSlot->id);
                    counter_tmp = D_8004DAD4;
                    soundSlot->active = 0;
                    counter_tmp++;
                    D_8004DAD4 = counter_tmp;
                }
            }
            break;
        case 4:
            sndp_set_sound(soundPlayer, soundSlot->id);
            soundState = sndp_sound_state(soundPlayer);
            if (soundState == 0) {
                sndp_free_sound(soundPlayer, soundSlot->id);
                counter_tmp = D_8004DAD4;
                soundSlot->active = 0;
                counter_tmp++;
                D_8004DAD4 = counter_tmp;
            } else {
                if (soundState != 2) {
                    alSndpStop(soundPlayer);
                }
                soundSlot->active = 2;
            }
            break;
        case 0:
            if (freeSlot == -1) {
                freeSlot = slotIndex;
            }
            break;
        case 3:
        case 5:
            break;
        }
    }
    while (receive_message(gAudioMesgQueue, &message, 0) != -1) {
        switch (*message) {
        case 0:
            stop_all_playing_sound_slots(soundPlayer);
            break;
        case 3:
            gMusicState.unk8 = message;
            break;
        case 4:
            queue_music_track(message);
            break;
        case 5:
            stop_playing_sound_by_tag(soundPlayer, message);
            break;
        case 6:
            freeSlot = find_and_retune_playing_sound(soundPlayer, message, freeSlot);
            break;
        case 2:
            freeSlot = start_sound_in_slot_and_find_next_free(soundPlayer, message, freeSlot, 1);
            break;
        case 1:
            freeSlot = start_sound_in_slot_and_find_next_free(soundPlayer, message, freeSlot, 0);
            break;
        }
    }
}
