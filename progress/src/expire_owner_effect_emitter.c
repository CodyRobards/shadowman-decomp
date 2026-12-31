s32 send_audio_sound_request(s32, s32, s32, s32); /* extern */
s32 queue_sound(s32, s32, s32);   /* extern */
s32 stop_sound(s32);                         /* extern */
s32 set_flag(s32);                     /* extern */
s32 flag_is_set(s32);                         /* extern */
s32 free_effect_emitter_if_expired(void *);                      /* extern */
extern s32 gGlobalStage;

typedef struct Emitter {
    u8 pad[0x44];
    s32 soundHandle;
    u8 pad48[8];
    s32 lifeTimerA;
    s32 lifeTimerB;
} Emitter;

typedef struct EmitterSlot {
    u8 pad[0x10];
    Emitter *emitter;
    u8 pad14[4];
    s32 expiryThreshold;
} EmitterSlot;

typedef struct EmitterOwner {
    u8 pad[8];
    EmitterSlot *slot;
} EmitterOwner;

/**
 * Retires the owner's effect emitter once its time is up: when the slot holds an emitter and the
 * effect clock reaches its expiry threshold, plays the expiry sound once (latched by flag 0xA6), stops
 * and clears the emitter's sound, zeroes its life timers, frees it if expired, and clears the slot
 * pointer.
 */
void expire_owner_effect_emitter(void *owner) {
    long soundHandle;
    Emitter *emitter;
    register void *temp_s1_placeholder;
    register EmitterSlot *slot;

    slot = ((EmitterOwner *)(owner))->slot;
    if ((slot->emitter != (Emitter *)NULL) && (gGlobalStage >= slot->expiryThreshold)) {
        if (flag_is_set(0xA6) == 0) {
            queue_sound(0x66, 0x3F, 0x7FFF);
            send_audio_sound_request(0, 0x34, 1, 0x7F);
            set_flag(0xA6);
        }
        emitter = slot->emitter;
        soundHandle = emitter->soundHandle;
        emitter->lifeTimerA = 0;
        emitter->lifeTimerB = 0;
        if (soundHandle != 0) {
            stop_sound(soundHandle);
            emitter->soundHandle = 0;
        }
        free_effect_emitter_if_expired(emitter);
        slot->emitter = NULL;
    }
}
