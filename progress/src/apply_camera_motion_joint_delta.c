typedef struct { char pad0[0x16]; s16 f16; } T518;
typedef struct { char pad0[0xC]; f32 x, y, z; } T568;
extern T518 gCameraMotion;
extern T568 gCamera;
extern s32 D_80072BD8;
extern s32 gCameraMotionJointIndex;
void transform_motion_point(T518 *, s32, s32 *, f32 *);

/**
 * When the camera-motion word at gCameraMotion+0x16 is at least 0x65, transform the zero point by the
 * current camera-motion joint (gCameraMotionJointIndex) and by the joint in D_80072BD8; each result is
 * that joint's translation. The difference between the two translations, scaled by the constant at
 * 0x218764, is added to the camera position (gCamera.x/y/z), so the camera follows the joint's
 * movement relative to the other joint.
 */
void apply_camera_motion_joint_delta(void) {
    s32 zeroPoint[3];
    f32 baseJointPos[3];
    f32 jointPos[3];
    f32 scale;
    if (gCameraMotion.f16 >= 0x65) {
        zeroPoint[0] = 0;
        zeroPoint[1] = 0;
        zeroPoint[2] = 0;
        transform_motion_point(&gCameraMotion, gCameraMotionJointIndex, zeroPoint, jointPos);
        transform_motion_point(&gCameraMotion, D_80072BD8, zeroPoint, baseJointPos);
        scale = *(f32 *)0x218764;
        gCamera.x += (jointPos[0] - baseJointPos[0]) * scale;
        gCamera.y += (jointPos[1] - baseJointPos[1]) * scale;
        gCamera.z += (jointPos[2] - baseJointPos[2]) * scale;
    }
}

