typedef struct {
    u8 pad00[0x1C];
    u16 reactionRequested;
    u8 pad1E[0x48 - 0x1E];
    s32 flags;
    u8 pad4C[0x9C - 0x4C];
    s16 reactionTimer;
    u8 pad9E[0x10C - 0x9E];
    s32 baseMotion;
} ActorReaction;

typedef struct {
    u8 pad00[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} BodyAuxState;

typedef struct {
    f32 x, y, z;
    u8 pad0C[0x58];
    BodyAuxState *aux;
} ActorBody;

s32 queue_sound(s32, s32, s32);
s32 sound_effect_suppression_active(void);
s32 random_next(void);
s32 start_motion(void *, s32, s32, s32, s32, s32);
s32 has_new_effect_change_trigger(void);
extern s32 D_80032700;
extern s32 D_800458F0;
extern u16 D_80052776;
extern ActorBody *gBody;
extern S_D_80075568_Position gCamera;
extern ActorReaction *gActor;

/**
 * Per-frame reaction update for the current actor. While the global flag
 * D_800458F0 is set, a pending reset is recorded and the reaction timer is
 * held at 2000. Otherwise a recorded reset zeroes the body auxiliary words
 * once, the reaction timer counts down, and when it has elapsed with the
 * camera within 1500 units (and actor flag bit 1 set) and a new effect
 * trigger is pending, motion 1 is started and a random voice sound
 * (0x36-0x3A) may play. A set reactionRequested instead starts motion 3
 * with a random sound 0x3B-0x3E. Sounds and motions are skipped while
 * sound_effect_suppression_active reports the audio side busy.
 */
void update_actor_reaction_timers(void) {
    f32 dx, dy, dz, dist;
    s32 soundId;

    dx = gCamera.x - gBody->x;
    dy = gCamera.y - gBody->y;
    dz = gCamera.z - gBody->z;
    dist = dx * dx + dy * dy + dz * dz;

    if (D_800458F0 == 0) {
        if (D_80032700 != 0) {
            gBody->aux->unkC = 0;
            gBody->aux->unkE = 0;
            D_80032700 = 0;
            gBody->aux->unk10 = 0;
        }
        if (gActor->reactionTimer > 0) {
            if (sound_effect_suppression_active() == 0) {
                gActor->reactionTimer -= D_80052776;
            }
        } else if (dist < 2250000.0f && (gActor->flags & 2)) {
            if (has_new_effect_change_trigger() == 1 && sound_effect_suppression_active() == 0) {
                gActor->reactionTimer = 500;
                start_motion(gBody, gActor->baseMotion, 1, 0, 0, 2);
                switch (random_next() % 6) {
                case 1:
                    queue_sound(0x36, 0x3F, 0x7FFF);
                    break;
                case 2:
                    queue_sound(0x37, 0x3F, 0x7FFF);
                    break;
                case 3:
                    queue_sound(0x3A, 0x3F, 0x7FFF);
                    break;
                case 4:
                    queue_sound(0x39, 0x3F, 0x7FFF);
                    break;
                case 5:
                    queue_sound(0x38, 0x3F, 0x7FFF);
                    break;
                case 0:
                    break;
                }
            }
        } else if (6250000.0f < dist) {
            gActor->reactionTimer = 0;
        }

        if (gActor->reactionRequested != 0) {
            gActor->reactionRequested = 0;
            if (sound_effect_suppression_active() == 0) {
                start_motion(gBody, gActor->baseMotion, 3, 0, 0, 2);
                switch (random_next() % 4) {
                case 0:
                    soundId = 0x3B;
                    break;
                case 1:
                    soundId = 0x3C;
                    break;
                case 2:
                    soundId = 0x3D;
                    break;
                default:
                    soundId = 0x3E;
                    break;
                }
                queue_sound(soundId, 0x3F, 0x7FFF);
            }
        }
    } else {
        D_80032700 = 1;
        gActor->reactionTimer = 2000;
    }
}
