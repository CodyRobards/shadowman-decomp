typedef struct { u8 pad00[0x24]; EffectVec pos; } BodyObject;
typedef struct { u8 pad00[4]; s16 mode; } ActorSubObject;
typedef struct {
    u8 pad00[0x44];
    s32 flags;
    u8 pad48[9];
    s8 state;
    u8 pad52[0x40];
    s16 subState;
    u8 pad94[0xE];
    s16 idleTimer;
    u8 padA4[0x68];
    ActorSubObject *subObject;
} ActorReaction;
extern BodyObject *gBody;
extern s32 gLevelId;
extern BodyObject gCamera;
extern ActorReaction *gActor;
extern s32 gActorTriggerCooldown;
s32 random_next(void);
void play_actor_anim(s32, s32);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void play_sound(s32, void *, s32);
void set_actor_state(s32);
s16 random_below(s32);

/* Per-frame idle/proximity update for the current actor. The idle timer
 * counts down; when it reaches zero (and the sub-object's mode is not 5) it
 * is reset to a random 63..126 frames and animation 5 is played. Then,
 * unless this is level 0x17 with the trigger cooldown still running, it
 * checks whether the camera is within the radius constant at 0x2148CC of
 * the body: distance_within_radius returns the squared distance when in
 * range and -1.0f otherwise (the constant at 0x2148D0), so a return value
 * differing from it means "in range". In range, the actor plays sound
 * 0x62 at the body, plays animation 1, and moves to state 3. Out of range
 * the same reaction happens rarely at random (random_below(0xFF) % 200
 * == 0), additionally setting state 3 at +0x51 and clearing flags bit 0.
 * The 0x2148CC/D0 addresses are float constants in an unsplit segment. */
void update_actor_idle_reaction(void) {
    if (gActor->idleTimer == 0) {
        if (gActor->subObject->mode != 5) {
            gActor->idleTimer = (random_next() & 0x3F) + 0x3F;
            play_actor_anim(5, 0x64);
        }
    } else {
        gActor->idleTimer--;
    }
    if (gLevelId != 0x17 || --gActorTriggerCooldown <= 0) {
        if (distance_within_radius(gCamera.pos.x, gCamera.pos.y, gCamera.pos.z,
                          gBody->pos.x, gBody->pos.y, gBody->pos.z,
                          *(f32 *)0x2148CC) != *(f32 *)0x2148D0) {
            play_sound(0x62, &gBody->pos, 0);
            play_actor_anim(1, 0x64);
            gActor->subState = 2;
            set_actor_state(3);
        } else if ((s16)(random_below(0xFF) % 200) == 0) {
            play_sound(0x62, &gBody->pos, 0);
            play_actor_anim(1, 0x64);
            { ActorReaction *actor = gActor; actor->state = 3; actor->subState = 2; }
            gActor->flags &= ~1;
            set_actor_state(3);
        }
    }
}
