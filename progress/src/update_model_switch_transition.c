typedef struct { f32 x, y, z; } Vec44F0C;
typedef struct { f32 m[3][3]; } Mtx44F0C;
extern void *gTransitionParticle; extern s32 gSaveMenuState;
void send_channel_stop_message(void); s32 receive_reply_is_zero(void *); void complete_state_transition(void *); s32 tick_countdown_timer(void *); void *spawn_transition_particle(void); s32 activate_model_and_snap_camera(f32 *, s8);

static inline void rotate_offset(Vec44F0C *rotated, Mtx44F0C *matrix, Vec44F0C *input) {
    rotated->x = input->y * matrix->m[0][1] + input->z * matrix->m[0][2];
    rotated->y = input->y * matrix->m[1][1] + input->z * matrix->m[1][2];
    rotated->z = input->y * matrix->m[2][1] + input->z * matrix->m[2][2];
}

/**
 * State-machine handler (called via a table) for a model-switch transition
 * on the state object at `transition` (state word +8, saved-state word
 * +0x38, frame pointer +0xC). State 0 clears the saved state. State 1
 * exchanges a message with the save-menu state, ticks the countdown timer
 * (+0x34) down, spawns the transition particle at the camera on the first
 * expired tick, and once that particle's timer at +0x54 has run down,
 * rotates a fixed camera offset by the frame matrix at frame+0x34, adds
 * the frame position at +0x58, activates the frame's model (+0x71) and
 * snaps the camera to it, advancing to state 3. State 3 completes the
 * transition. Always returns 1.
 */
s32 update_model_switch_transition(void *transition) {
    Vec44F0C offset;
    Vec44F0C cameraPos;
    s32 state;
    u8 *frame;

    state = *(s32 *)((u8 *)transition + 8);
    if (state == 1) goto s1;
    if (state == 0) goto s0;
    if (state == 2) goto done;
    if (state == 3) goto s3;
    goto done;
s1:
    receive_reply_is_zero(&gSaveMenuState);
    send_channel_stop_message();
    if (tick_countdown_timer(transition)) {
        if (*(s32 *)((u8 *)transition + 0x38) == state) {
            if (gTransitionParticle == 0 || *(f32 *)((u8 *)gTransitionParticle + 0x54) <= *(f32 *)0x20291C) {
                frame = *(u8 **)((u8 *)transition + 0xC);
                offset.x = 0.0f;
                offset.y = *(f32 *)0x202920;
                offset.z = *(f32 *)0x202924;
                rotate_offset(&cameraPos, (Mtx44F0C *)(frame + 0x34), &offset);
                cameraPos.x += *(f32 *)(frame + 0x58);
                cameraPos.y += *(f32 *)(frame + 0x5C);
                cameraPos.z += *(f32 *)(frame + 0x60);
                activate_model_and_snap_camera((f32 *)&cameraPos, *(s8 *)(frame + 0x71));
                *(s32 *)((u8 *)transition + 8) = 3;
                *(s32 *)((u8 *)transition + 0x38) = 0;
            }
        } else {
            gTransitionParticle = spawn_transition_particle();
            *(s32 *)((u8 *)transition + 0x38) = state;
        }
    }
    goto done;
s0:
    *(s32 *)((u8 *)transition + 0x38) = 0;
    goto done;
s3:
    complete_state_transition(transition);
done:
    return 1;
}
