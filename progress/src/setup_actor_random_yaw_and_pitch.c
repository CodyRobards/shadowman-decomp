extern s32 random_next();
extern void set_current_actor();
extern void restore_current_actor(void *);
extern s32 force_play_actor_anim(s32, s32);

/* Current actor's body transform: rotation angles (pitch, yaw, roll)
 * at +0x18, so yaw is rotation[1] at +0x1C. */
typedef struct {
    u8 pad00[0x18];
    f32 rotation[3];
    f32 position[3];
} SetupActorBody;

/* Current actor node (the same node update_actor_state_machine updates and
 * update_actor_body_pitch reads): flags at +0x44, turn/weapon timers
 * at +0xA8/+0xAC, yaw step at +0x9E (added to the body yaw each frame
 * in the turn states), and the pitch target at +0xBC. The float at
 * +0xB0 and the pitch at +0xBC are loaded from the ROM constants at
 * 0x2146D4/0x2146D8, which follow the pitch-constant series at
 * 0x2146C0 used by update_actor_body_pitch. */
typedef struct {
    u8 pad00[0x44];
    u32 flags;
    u8 pad48[0x90 - 0x48];
    s16 field90;
    s16 field92;
    s16 field94;
    s16 field96;
    u8 pad98[2];
    s16 field9A;
    s16 field9C;
    s16 yawStep;
    s16 fieldA0;
    s16 fieldA2;
    u8 padA4[4];
    s16 turnTimer;
    s16 fieldAA;
    s16 fieldAC;
    s16 fieldAE;
    f32 fieldB0;
    f32 fieldB4;
    u8 padB8[4];
    f32 pitch;
} SetupActorNode;

extern SetupActorBody *gBody;
extern SetupActorNode *gActor;

/**
 * Sets up the current actor for the behaviour updated by
 * update_actor_state_machine: gives the body a random yaw (0..359 degrees), loads
 * the ROM float constants at 0x2146D4/0x2146D8 into the actor's fields
 * at +0xB0 and its pitch target at +0xBC, resets the turn timer to
 * 150 and the field at +0xAC to 2 (the values the update re-arms them
 * with), plays animation 0, clears the field at +0x90, sets the yaw
 * step to 5, sets flag bits 2 and 17, then restores the previous
 * current actor.
 */
void setup_actor_random_yaw_and_pitch(void) {
    s32 yawRoll;
    f32 fieldB0Value;
    f32 pitchValue;

    set_current_actor();
    yawRoll = random_next();
    fieldB0Value = *(f32 *)0x2146D4;
    pitchValue = *(f32 *)0x2146D8;
    gBody->rotation[1] = (f32)(yawRoll % 360);
    gActor->fieldB0 = fieldB0Value;
    gActor->pitch = pitchValue;
    gActor->turnTimer = 0x96;
    gActor->fieldAC = 2;
    force_play_actor_anim(0, 0);
    gActor->field90 = 0;
    gActor->yawStep = 5;
    gActor->flags |= 0x20004;
    restore_current_actor(gActor);
}
