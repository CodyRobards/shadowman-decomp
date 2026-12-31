typedef struct { f32 x, y, z; } Vec_80250150;
typedef struct { Vec_80250150 pos; f32 time; f32 speed; s32 track; } Emit_80250150;
typedef struct { u8 pad0[0x18]; Vec_80250150 rot; Vec_80250150 pos; } Obj_80250150;
typedef struct { u8 pad0[8]; Obj_80250150 *obj; u8 padC[0xA]; s16 state; } Task_80250150;
typedef struct { u8 pad0[0xC]; Vec_80250150 unkC; Vec_80250150 rot; Vec_80250150 pos; } Cam_80250150;
extern Emit_80250150 gAnimEmitterA;
extern Emit_80250150 gAnimEmitterB;
extern u8 gAnimationArchive[];
extern u8 gYawMatrix[];
extern s32 gCameraSweepSoundNode;
extern Vec_80250150 gCameraSweepPosition;
extern Vec_80250150 gCameraSweepRotation;
extern Cam_80250150 gCamera;
s32 play_sound_at(u8 *, s32, s32);
s32 get_anim_track(void *, s32);
void advance_anim_player(Emit_80250150 *);
void calc_angles_to_target(Emit_80250150 *, Emit_80250150 *, Vec_80250150 *);
void build_yaw_matrix(f32);
void transform_vector(f32, f32, f32, Vec_80250150 *, void *);

/**
 * Scripted camera-sweep task. On its first frame (state 0) it loads the
 * shared animation track 0x135 into both anim emitters and starts sound
 * 0x145 at the object's position. On later frames it advances both
 * emitters, puts the object at emitter A's sampled position (with a
 * height adjustment), aims the camera from A toward B, places the camera
 * behind A along that yaw, drifts the yaw a little each frame, and
 * clears the camera's unkC vector.
 */
void update_camera_sweep_task(Task_80250150 *task) {
    Obj_80250150 *obj = task->obj;

    if (task->state == 0) {
        s32 track = get_anim_track(gAnimationArchive, 0x135);
        gAnimEmitterA.track = track;
        gAnimEmitterB.track = track;
        task->state++;
        gCameraSweepSoundNode = play_sound_at((u8 *)&obj->pos, 0x7F, 0x145);
    } else {
        Vec_80250150 cameraOffset;
        f32 heightOffset;
        f32 sideOffset;

        advance_anim_player(&gAnimEmitterA);
        advance_anim_player(&gAnimEmitterB);
        obj->pos.x = gAnimEmitterA.pos.x;
        heightOffset = *(f32 *)0x2031B0;
        obj->pos.y = gAnimEmitterA.pos.y - *(f32 *)0x2031AC + heightOffset;
        obj->pos.z = gAnimEmitterA.pos.z;
        calc_angles_to_target(&gAnimEmitterA, &gAnimEmitterB, &obj->rot);
        gCamera.rot.x = obj->rot.x;
        gCamera.rot.y = obj->rot.y;
        gCamera.rot.z = obj->rot.z;
        build_yaw_matrix(obj->rot.y);
        transform_vector(0.0f, *(f32 *)0x2031B4, 170.0f, &cameraOffset, gYawMatrix);
        gCamera.pos.x = gAnimEmitterA.pos.x + cameraOffset.x;
        gCamera.pos.y = gAnimEmitterA.pos.y + cameraOffset.y + heightOffset;
        gCamera.pos.z = gAnimEmitterA.pos.z + cameraOffset.z;
        sideOffset = *(f32 *)0x2031B8;
        transform_vector(0.0f, sideOffset, sideOffset, &cameraOffset, gYawMatrix);
        gCameraSweepPosition.x = gAnimEmitterA.pos.x + cameraOffset.x;
        gCameraSweepPosition.y = gAnimEmitterA.pos.y + cameraOffset.y + heightOffset;
        gCameraSweepPosition.z = gAnimEmitterA.pos.z + cameraOffset.z;
        obj->rot.y += *(f32 *)0x2031BC;
        gCameraSweepRotation.x = obj->rot.x;
        gCameraSweepRotation.y = obj->rot.y;
        gCameraSweepRotation.z = obj->rot.z;
        gCamera.unkC.x = 0.0f;
        gCamera.unkC.y = 0.0f;
        gCamera.unkC.z = 0.0f;
    }
}
