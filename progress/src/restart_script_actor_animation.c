s32 stop_sound(s32);
s32 start_motion(s32, void *, s32, s32, s32, s32);
extern s32 gBody;
extern u16 gCurrentActorType;

/* Animation state of the current actor (pointed to by gActor+0x10C):
 * anim is the current animation id at +4, flags at +0x1C (bit 1 is
 * cleared when a motion is forcibly restarted). */
typedef struct { u8 pad0[4]; s16 anim; u8 pad6[0x16]; u16 flags; } AnimState;

/* Current actor node: only the fields this restart path touches -
 * the type byte at +0x3B, the playing sound handle at +0x108 and
 * the animation state pointer at +0x10C. */
typedef struct { u8 pad0[0x3B]; u8 type3B; u8 pad3C[0x108 - 0x3C]; s32 soundHandle; AnimState *anim; } CurrentActor;

/* One entry of a script actor's animation table: nextAnim (+2) is the
 * follow-on animation handed to start_motion. */
typedef struct { u16 unk0; u16 nextAnim; } AnimEntry;

/* Script actor whose animation is being played: unk66 is cleared when
 * a restart happens, entries is its animation-entry table at +0x70. */
typedef struct { u8 pad0[0x66]; u8 unk66; u8 pad67[9]; AnimEntry *entries; } ScriptActor;

extern CurrentActor *gActor;

/**
 * Forced path of play_script_actor_animation (taken when the script
 * actor's +0x67 byte was set, which the caller has already cleared):
 * when the requested animation differs from the actor's current one
 * or the current animation state has flag bit 1 set, and the current
 * actor's type byte still matches the dispatcher snapshot
 * (gCurrentActorType), restart the requested motion with
 * start_motion, clear anim flag bit 1, stop and clear the actor's
 * playing sound, clear the script actor's +0x66 byte and return 1.
 * Returns 0 when no restart happens.
 */
s32 restart_script_actor_animation(ScriptActor *scriptActor, s32 requestedAnim) {
    s16 currentAnim;
    s32 soundHandle;
    AnimState *animState;
    AnimState *restartedAnimState;
    u16 nextAnim;

    animState = gActor->anim;
    currentAnim = animState->anim;
    nextAnim = scriptActor->entries[currentAnim].nextAnim;
    if (currentAnim != requestedAnim || (animState->flags & 2)) {
        if (gActor->type3B == gCurrentActorType) {
            start_motion(gBody, gActor->anim, requestedAnim, 0xA, (s32)nextAnim, 2);
            restartedAnimState = gActor->anim;
            restartedAnimState->flags = (u16)(restartedAnimState->flags & 0xFFFD);
            soundHandle = gActor->soundHandle;
            if (soundHandle != 0) {
                stop_sound(soundHandle);
                gActor->soundHandle = 0;
            }
            scriptActor->unk66 = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}
