#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void play_sound(s32, void *, s32);       /* extern */
extern s32 gFallingObjectState;

/* Falling object whose position (+0x24) the sound is played at; same
 * layout the neighbouring looping-falling-object handler uses. */
typedef struct {
    u8 pad00[0x24];
    EffectVec position;
} FallingObjectSoundActor;

/* Entry handed to activate_falling_object_with_sound: actor at +8. */
typedef struct {
    u8 pad00[8];
    FallingObjectSoundActor *actor;
} FallingObjectSoundTask;

/**
 * Starts a falling object: plays a positional sound at the actor's
 * position (play_sound's -1 first argument selects the default sound),
 * then sets gFallingObjectState to 1, the active/falling state that
 * update_falling_object_yaw and the looping falling-object update
 * advance from.
 */
void activate_falling_object_with_sound(FallingObjectSoundTask *task) {
    play_sound(-1, &task->actor->position, 0);
    gFallingObjectState = 1;
}
