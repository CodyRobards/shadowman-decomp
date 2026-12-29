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
extern u8 D_8004DF20[];
void update_music(void);
void sndp_set_sound(void *, s16);
s32 sndp_sound_state(void *);
void sndp_free_sound(void *, s16);
void alSndpSetVol(void *, s16);
void alSndpPlay(void *);
void alSndpStop(void *);
s32 receiveMessage(void *, void *, s32);
void func_801085C4(void *);
void func_8010830C(void *);
void func_80108568(void *, void *);
s32 func_801084D0(void *, void *, s32);
s32 func_8010836C(void *, void *, s32, s8);

void func_80108630(void) {
    s32 *msg;
    s32 index;
    s32 i;
    s32 state;
    u8 counter_tmp;
    SndSlot *slot;
    void *sndp;

    sndp = &gSoundPlayer;
    update_music();
    index = -1;
    slot = gSoundPlayer.slots;
    for (i = 0; i < 16; i++, slot++) {
        switch (slot->active) {
        case 2:
            sndp_set_sound(sndp, slot->id);
            if (sndp_sound_state(sndp) == 0) {
                sndp_free_sound(sndp, slot->id);
                counter_tmp = D_8004DAD4;
                slot->active = 0;
                counter_tmp++;
                D_8004DAD4 = counter_tmp;
            }
            break;
        case 6:
            slot->active = 1;
            sndp_set_sound(sndp, slot->id);
            alSndpSetVol(sndp, (s16)(slot->unkA * gAudioVolumes));
            /* fall through */
        case 1:
            sndp_set_sound(sndp, slot->id);
            if (sndp_sound_state(sndp) == 0) {
                if (slot->unk7 != 0) {
                    alSndpPlay(sndp);
                } else {
                    sndp_free_sound(sndp, slot->id);
                    counter_tmp = D_8004DAD4;
                    slot->active = 0;
                    counter_tmp++;
                    D_8004DAD4 = counter_tmp;
                }
            }
            break;
        case 4:
            sndp_set_sound(sndp, slot->id);
            state = sndp_sound_state(sndp);
            if (state == 0) {
                sndp_free_sound(sndp, slot->id);
                counter_tmp = D_8004DAD4;
                slot->active = 0;
                counter_tmp++;
                D_8004DAD4 = counter_tmp;
            } else {
                if (state != 2) {
                    alSndpStop(sndp);
                }
                slot->active = 2;
            }
            break;
        case 0:
            if (index == -1) {
                index = i;
            }
            break;
        case 3:
        case 5:
            break;
        }
    }
    while (receiveMessage(D_8004DF20, &msg, 0) != -1) {
        switch (*msg) {
        case 0:
            func_801085C4(sndp);
            break;
        case 3:
            gMusicState.unk8 = msg;
            break;
        case 4:
            func_8010830C(msg);
            break;
        case 5:
            func_80108568(sndp, msg);
            break;
        case 6:
            index = func_801084D0(sndp, msg, index);
            break;
        case 2:
            index = func_8010836C(sndp, msg, index, 1);
            break;
        case 1:
            index = func_8010836C(sndp, msg, index, 0);
            break;
        }
    }
}
