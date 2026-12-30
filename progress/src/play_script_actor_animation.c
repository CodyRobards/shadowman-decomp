typedef struct { u8 pad0[0x2E]; s16 loop; u8 pad30[8]; } AnimDef;
typedef struct { u8 pad0[4]; s16 anim; u8 pad6[0x1C - 6]; u16 flags; u8 pad1E[0x12]; AnimDef *defs; } AnimState;
typedef struct { u8 pad0[0x108]; s32 unk108; AnimState *anim; } Obj8007AFF8;
typedef struct { u16 unk0; u16 unk2; } AnimEntry;
typedef struct { u8 pad0[0x66]; u8 unk66; u8 unk67; u8 pad68[8]; AnimEntry *entries; } Actor10BD70;
u8 restart_script_actor_animation(Actor10BD70 *, s32);
s32 stop_sound();
s32 start_motion(s32, AnimState *, s32, s32, s32, s32);
extern s32 gBody;
extern Obj8007AFF8 *gActor;

/* Plays a requested script animation on the current actor if needed: returns 0
   when the script actor has no animation-entry table; if its +0x67 byte is set
   it clears it and delegates to restart_script_actor_animation; otherwise, when the current
   animation loops and differs from the requested one, or when it does not loop
   but flag 2 is set, it stops any playing sound (gActor+0x108), calls
   start_motion(gBody, animState, requestedAnim, 0xA, nextAnim, 2), clears anim
   flag 2 and the actor's +0x66 byte, and returns 1. */
s32 play_script_actor_animation(Actor10BD70 *scriptActor, s32 requestedAnim) {
    s32 currentAnim;
    s32 nextAnim;
    Obj8007AFF8 *cachedActor;
    AnimState *animState;

    if (scriptActor->entries == NULL) {
        return 0;
    }
    if (scriptActor->unk67 != 0) {
        scriptActor->unk67 = 0;
        return restart_script_actor_animation(scriptActor, requestedAnim);
    }
    animState = gActor->anim;
    currentAnim = animState->anim;
    nextAnim = scriptActor->entries[currentAnim].unk2;
    if (animState->defs[currentAnim].loop == 1) {
        if (currentAnim != requestedAnim) {
    if (gActor->unk108 != 0) {
        stop_sound(gActor->unk108);
        gActor->unk108 = 0;
    }
    start_motion(gBody, gActor->anim, requestedAnim, 0xA, nextAnim, 2);
    gActor->anim->flags &= ~2;
    scriptActor->unk66 = 0;
    return 1;
        }
    } else if (animState->flags & 2) {
    if (gActor->unk108 != 0) {
        stop_sound(gActor->unk108);
        gActor->unk108 = 0;
    }
    start_motion(gBody, gActor->anim, requestedAnim, 0xA, nextAnim, 2);
    gActor->anim->flags &= ~2;
    scriptActor->unk66 = 0;
    return 1;
    }
    return 0;
}
