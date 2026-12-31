typedef struct { f32 x, y, z; } Vec3_8024763C;
typedef struct { u8 pad_0[0x24]; Vec3_8024763C pos; } Obj_80075568;
typedef struct { s32 active; u8 pad_4[0x24]; Vec3_8024763C vel; } Shot_8024763C;
extern void trace_line_mode1(f32 *, f32 *, f32);
extern s32 gCameraShotVelocityScale;
extern s32 gTraceResult;
extern u16 gCameraMotionTable[];
extern u8 gCamera[];

/**
 * Called during object animation advance. If the actor's child object has flag 4 set and its shot is
 * active, it traces a line from the camera position (lowered by a constant) along the shot velocity
 * and, if nothing is hit, moves the camera by that velocity scaled by gCameraShotVelocityScale. It then resets that
 * scale to 0 and clears bit 0x40 in two camera-motion table entries.
 */
void move_camera_along_shot_velocity(void *entry) {
    void *owner = *(void **)((u8 *)entry + 8);
    void *child = *(void **)((u8 *)owner + 0x68);

    if (child != 0 && (**(s32 **)((u8 *)child + 0x10) & 4)) {
        Shot_8024763C *shot = *(Shot_8024763C **)((u8 *)owner + 0x6C);

        if (shot->active != 0) {
            Obj_80075568 *obj;
            Vec3_8024763C end;
            Vec3_8024763C start;

            if (gCameraShotVelocityScale == 0) {
                gCameraShotVelocityScale = 1;
            }
            obj = (Obj_80075568 *)gCamera;
            start.x = obj->pos.x;
            start.y = obj->pos.y - *(f32 *)0x202C70;
            start.z = obj->pos.z;
            end.x = obj->pos.x + shot->vel.x * gCameraShotVelocityScale;
            end.y = obj->pos.y + shot->vel.y * gCameraShotVelocityScale - *(f32 *)0x202C70;
            end.z = obj->pos.z + shot->vel.z * gCameraShotVelocityScale;
            trace_line_mode1(&start.x, &end.x, 10.0f);
            if (gTraceResult == 0) {
                obj->pos.x += shot->vel.x * gCameraShotVelocityScale;
                obj->pos.y += shot->vel.y * gCameraShotVelocityScale;
                obj->pos.z += shot->vel.z * gCameraShotVelocityScale;
            }
            {
                s32 clearMask = ~0x40;
                gCameraShotVelocityScale = 0;
                gCameraMotionTable[0x378 / 2] &= clearMask;
                gCameraMotionTable[0x7A0 / 2] &= clearMask;
            }
        }
    }
}

