typedef struct {
    s32 state;
    f32 basePitch;
    f32 pitchOffset;
    s32 unkC;
    s32 soundHandle;
} PitchSweepState;

typedef struct {
    u8 pad00[0x18];
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 position[3];
    u8 pad30[4];
    f32 matrix[9];
    u8 pad58[0x14];
    PitchSweepState *state;
    u8 pad70[0xA];
    s16 trigger;
} TriggeredPitchObject;

typedef struct {
    u8 pad00[8];
    TriggeredPitchObject *object;
} TriggeredPitchHolder;

typedef struct {
    u8 pad0[0x16];
    s16 field16;
} S80075510;

s32 play_sound_at(void *, s32, s32);
void stop_sound(s32);
void build_matrix(void *, void *, void *);
extern f32 gFrameDelta;
extern S80075510 *D_80075510;

/**
 * Triggered pitch sweep for a puzzle object: state 0 saves the object's pitch as the base, state 1
 * waits for its trigger word then starts sound 0x17B, and state 2 advances pitch by gFrameDelta toward
 * the limit (then stops the sound and returns to state 0), rebuilding the object's matrix each frame.
 */
void update_triggered_pitch_object(TriggeredPitchHolder *holder) {
    TriggeredPitchObject *object = holder->object;
    PitchSweepState *state = object->state;

    switch (state->state) {
    case 0:
        {
            f32 savedPitch = object->pitch;
            state->state = 1;
            state->basePitch = savedPitch;
        }
        object->trigger = 0;
        break;
    case 1:
        if (object->trigger == 1) {
            state->pitchOffset = 0.0f;
            state->state = 2;
            object->trigger = 0;
            D_80075510->field16 = 2;
            state->soundHandle = play_sound_at(object->position, 0x7F, 0x17B);
        }
        break;
    case 2:
        state->pitchOffset += gFrameDelta * *(f32 *)0x203830;
        if (*(f32 *)0x203834 <= state->pitchOffset) {
            state->pitchOffset = *(f32 *)0x203834;
            state->state = 0;
            stop_sound(state->soundHandle);
        }
        D_80075510->field16 = 2;
        object->pitch = state->basePitch + state->pitchOffset;
        build_matrix(&object->pitch, object->matrix, object->position);
        break;
    }
}
