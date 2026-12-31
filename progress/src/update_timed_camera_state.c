typedef struct { f32 x, y, z; } V43B08;
typedef struct { u8 pad0[0x24]; f32 cameraPos[3]; u8 pad30[4]; u8 matrix[0x24]; V43B08 position; u8 pad64[0xD]; s8 modelId; } C43B08;
typedef struct { s32 flags; s32 status; } F43B08;
typedef struct { u8 pad0[4]; s32 flags; s32 state; C43B08 *model; F43B08 *subState; u8 pad14[4]; s32 duration; u8 pad1C[0x1C]; s32 holdTimer; } A43B08;
typedef struct { u8 pad0[0x16]; s16 unk16; } P43B08;
extern u8 gSaveMenuState[];
extern s32 D_80045C40;
extern P43B08 *D_80075510;
extern V43B08 D_80070798;
extern s32 gCameraModeIndex;
extern s32 gObjectList;
extern s32 gActiveModelId;
extern u8 gMode2Camera[];
extern s32 gTimedCameraOverrideState;
extern s32 gFrameTicks;
extern s8 gSceneObjectId;
extern s32 D_80075B20;
extern s32 D_8002D48C;
s32 receive_reply_is_zero(s32);
void send_channel_stop_message(void);
s32 tick_countdown_timer(A43B08 *);
void transform_vector(f32, f32, f32, void *, void *);
void set_active_model(s32, s32, s32);
void set_mode2_camera_position_and_target(void *, void *, void *);
void complete_state_transition(A43B08 *);

/**
 * One step of a timed camera-override state machine (always returns 1).
 * State 1 waits for the countdown timer to expire, then switches to
 * camera mode 3 aimed at a point 1000 units ahead of the model and
 * makes that model active. State 2 holds that camera for `duration`
 * ticks (paused while gTimedCameraOverrideState == 1, ended early if it becomes 2),
 * then restores camera mode 0 and the scene object as active model.
 * State 3 runs the shared transition-completion helper and finishes
 * in state 4 unless flag bit 1 requests a restart.
 */
s32 update_timed_camera_state(A43B08 *step) {
    F43B08 *subState = step->subState;
    C43B08 *model = step->model;

    switch (step->state) {
    case 0:
        break;
    case 1:
        receive_reply_is_zero((s32)gSaveMenuState);
        send_channel_stop_message();
        if (tick_countdown_timer(step)) {
            if (subState->flags & 0x40) {
                D_80045C40 = 0;
                D_80075510->unk16 = 1;
            }
            step->holdTimer = step->duration;
            transform_vector(0.0f, 0.0f, 1000.0f, &D_80070798, model->matrix);
            D_80070798.x += model->position.x;
            D_80070798.y += model->position.y;
            D_80070798.z += model->position.z;
            gCameraModeIndex = 3;
            gActiveModelId = model->modelId;
            set_active_model(gObjectList, gActiveModelId, 1);
            set_mode2_camera_position_and_target(gMode2Camera, model->cameraPos, &D_80070798);
            step->state = 2;
        } else {
            step->state = 0;
        }
        break;
    case 2:
        if (gTimedCameraOverrideState != 1) {
            step->holdTimer -= gFrameTicks;
        }
        if (step->holdTimer < 0 || gTimedCameraOverrideState == 2) {
            gCameraModeIndex = 0;
            D_80075510->unk16 = 2;
            gTimedCameraOverrideState = 0;
            {
                s32 sceneObjectId;
                do {
                    sceneObjectId = gSceneObjectId;
                    step->state = 3;
                } while (0);
                gActiveModelId = sceneObjectId;
            }
        }
        break;
    case 3:
        if (D_80075B20 < D_8002D48C) {
            if (step->subState->status == 1) {
                step->subState->status = 0;
            }
        }
        complete_state_transition(step);
        D_80075510->unk16 = 2;
        gTimedCameraOverrideState = 0;
        if (!(step->flags & 1)) {
            step->state = 4;
        }
        break;
    case 4:
        break;
    }
    return 1;
}
