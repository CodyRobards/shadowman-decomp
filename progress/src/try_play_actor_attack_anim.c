extern u32 random_next(void);
extern void set_actor_state(u8);
extern void play_sound(s32, s32, s32);
extern void play_actor_anim(s32);
extern u8 set_state_if_anim_done(u8);
extern void reset_actor_attack_state(void);

typedef struct {
    u8 pad0[2];
    s16 soundId;
} AttackAnimSound;

typedef struct {
    s32 unk0;
    AttackAnimSound *sound;
} AttackAnim;

typedef struct {
    AttackAnim *anim;
    u8 pad4[0x34];
} AttackAnimEntry;

typedef struct {
    u8 pad0[0x30];
    AttackAnimEntry *animEntries;
} AttackAnimModel;

typedef struct {
    u8 pad0[0x40];
    u8 weaponIndex;
    u8 pad41[3];
    s32 flags;
    u8 pad48[0xC];
    u8 field54;
    u8 pad55[0xB7];
    AttackAnimModel *model;
} ActorAttackState;

typedef struct {
    u8 pad0[0xF];
    u8 rollThreshold;
    u8 pad10[0x5C];
} WeaponInfo80275274;

extern WeaponInfo80275274 gWeaponInfo[];
extern s32 gBody;
extern ActorAttackState *gActor;

/**
 * Actor attack-animation helper used by AI states (animId around 0xF-0x12,
 * nextState 2 or 0x15; the middle argument, always 75 from callers, is
 * unused). It sets the actor's +0x54 byte to 10, and on first entry (flags
 * bit 0x1000 clear) rolls 0-99 against the current weapon's roll threshold;
 * if the roll exceeds it, the actor switches to nextState and the attack
 * animation's sound plays. On later calls it plays animId until
 * set_state_if_anim_done(nextState) reports done, then resets the attack
 * state, sets flags bit 0x40 and returns 1.
 */
s32 try_play_actor_attack_anim(s32 animId, s32 unusedArg1, s32 nextState) {
    u32 roll;
    AttackAnim *anim;
    AttackAnimSound *sound;

    gActor->field54 = 0xA;
    if (!(gActor->flags & 0x1000)) {
        gActor->flags |= 0x1000;
        roll = (s32) random_next() % 100;
        if (gWeaponInfo[gActor->weaponIndex].rollThreshold < roll) {
            set_actor_state(nextState);
            anim = gActor->model->animEntries[animId].anim;
            if (anim != 0) {
                sound = anim->sound;
                if (sound != 0) {
                    if (sound->soundId == -1) {
                        goto fail;
                    }
                    play_sound(sound->soundId, gBody + 0x24, 0);
                }
            }
        }
        return 0;
    }
    gActor->flags |= 0x1000;
    play_actor_anim(animId);
    if (set_state_if_anim_done(nextState) != 1) {
fail:
        return 0;
    }
    reset_actor_attack_state();
    gActor->flags |= 0x40;
    return 1;
}
