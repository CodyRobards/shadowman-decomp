typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec8025A9C0;
typedef struct {
    s32 state;
    s32 savedTriggerValue;
} BeamActorState8025A9C0;
typedef struct {
    u8 pad00[0x18];
    f32 rotX;
    f32 rotY;
    u8 pad20[4];
    Vec8025A9C0 pos;
    u8 pad30[4];
    f32 matrix[9];
    u8 pad58[0x14];
    BeamActorState8025A9C0 *state;
    u8 pad70[8];
    u16 flags;
    s16 triggerValue;
    u8 pad7C[2];
    u16 beamFlags;
} BeamActorObject8025A9C0;
typedef struct {
    u8 pad00[8];
    BeamActorObject8025A9C0 *object;
} BeamActorNode8025A9C0;

extern s32 gActorSlots[];
extern s16 gBeamVoicePlayer1;
extern s16 gBeamVoicePlayer2;
void build_rotation_matrix(void *, void *, void *);
s32 decrement_actor_instance_count(s32);
s32 set_flag(s32);
s32 flag_is_set(s32);

/**
 * Beam-actor state machine for counted actor 1. State 0 saves the object's
 * trigger value (+0x7A), clears it, builds the object's rotation matrix from
 * its angles (+0x18), position (+0x24) and matrix (+0x34), and either finishes
 * at once (state 2, beam flag bit 0x400 cleared) if the flag
 * savedTriggerValue + 0x72 is already set, or arms itself (state 1, bit 0 of
 * the +0x78 flags set). State 1 completes when another system writes 1 into
 * the trigger value: it clears bit 0x400, finishes, releases actor instance 1
 * from whichever player slot holds it (invalidating that player's beam voice
 * s16), and sets the saved flag.
 */
void update_beam_actor_instance_state(BeamActorNode8025A9C0 *node) {
    s16 triggerValue;
    s32 stateValue;
    BeamActorObject8025A9C0 *object;
    BeamActorState8025A9C0 *state;

    object = node->object;
    state = object->state;
    stateValue = state->state;
    switch (stateValue) {
    case 0:
        state->savedTriggerValue = object->triggerValue;
        object->triggerValue = 0;
        build_rotation_matrix(&object->rotX, object->matrix, &object->pos);
        if (flag_is_set(state->savedTriggerValue + 0x72) != 0) {
            object->beamFlags &= ~0x400;
            state->state = 2;
            return;
        }
        object->flags |= 1;
        state->state = 1;
        return;
    case 1:
        triggerValue = object->triggerValue;
        if (triggerValue == stateValue) {
            object->beamFlags &= ~0x400;
            state->state = 2;
            object->triggerValue = 0;
            if (gActorSlots[1] == triggerValue) {
                decrement_actor_instance_count(1);
                gBeamVoicePlayer1 = -1;
            } else if (gActorSlots[5] == triggerValue) {
                decrement_actor_instance_count(1);
                gBeamVoicePlayer2 = -1;
            }
            set_flag(state->savedTriggerValue + 0x72);
        }
        return;
    }
}
