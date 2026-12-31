typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s32 frame; u8 pad04[8]; s32 active; void *anim; } AnimRuntimeState;
typedef struct { u8 pad00[8]; s32 frameCount; } AnimInfo;
typedef struct { s32 unused00; s32 restartTimer; } AnimDelayState;
typedef struct { u8 pad00[0x24]; Vec3f pos; u8 pad30[0x38]; AnimRuntimeState *state; AnimDelayState *delayState; u8 pad70[0xc]; s16 restartDelay; } AnimatedShakeObject;
typedef struct { u8 pad00[8]; AnimatedShakeObject *object; u8 pad0C[0xa]; s16 started; } AnimatedShakeEntry;
s32 play_sound(s16, s32, s32);
u32 random_next(void);
f32 distance_between_points(Vec3f *, Vec3f *);
void add_camera_shake(f32, void *, s32, s32);
extern u8 gCameraPos[];
/**
 * Update an animated object that can shake the camera.
 *
 * While its restart timer runs the object is inactive at frame 0 and the
 * timer counts down. Otherwise it is active: on first entry it starts at a
 * random animation frame, frame 2 plays its sound, and if the camera is
 * within range during frames 4-11 it jumps to frame 12 and shakes the
 * camera. At frame 0x15 it reloads the restart timer from its delay field,
 * so the animation pauses before playing again.
 */
void update_animated_object_camera_shake(AnimatedShakeEntry *entry) {
    AnimatedShakeObject *object = entry->object;
    AnimDelayState *delayState = object->delayState;
    AnimRuntimeState *state = object->state;
    AnimInfo *animInfo = state->anim;
    if (delayState->restartTimer) {
        state->active = 0;
        state->frame = 0;
        delayState->restartTimer--;
    } else {
        state->active = 1;
        if (entry->started == 0) {
            entry->started = 1;
            state->frame = (s32)random_next() % (s32)animInfo->frameCount;
        }
        if (distance_between_points((Vec3f *)gCameraPos, (Vec3f *)object) < *(f32 *)0x202EBC && (u32)(state->frame - 4) < 8) {
            state->frame = 12;
            add_camera_shake(*(f32 *)0x202EC0, object, 1, 0x16);
        }
        if (state->frame == 2) play_sound(0x17E, (s32)&object->pos, 0);
        if (state->frame == 0x15) delayState->restartTimer = object->restartDelay;
    }
}
