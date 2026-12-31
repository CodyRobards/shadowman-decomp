typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    char pad0[0x1E8];
    Vec3 position;
    char pad1F4[0x200 - 0x1F4];
    Vec3 anglesFromPoints;
    Vec3 targetAngles;
    char pad218[0x24C - 0x218];
    f32 shakeAngle;
    char pad250[0x2F0 - 0x250];
    Vec3 pointA;
    Vec3 pointB;
    char pad308[0x37C - 0x308];
    s32 targetIndex;
} SBF58;
typedef struct { s32 a; s32 b; Vec3 *v; s32 c; s32 d; } T45930;

extern s32 D_8007C2D0;
extern f32 gCameraShakeAmplitude;
extern f32 gCameraShakePhase;
extern SBF58 gScriptQueueState;
extern T45930 gObjectTypeTable[];
extern char D_8007C140[];
extern char gMode4Camera[];
extern void apply_camera_offset(void);
extern void smooth_camera_position(void);
extern void smooth_camera_angles(void);
extern void advance_mode4_camera_points(void);
extern void refresh_view_camera_matrices(void *);
extern void update_camera_mode4(void *);
extern void calc_angles_to_target(f32 *, f32 *, f32 *);
extern f64 math_sin_double(f64);

/*
 * Camera update selected by mode D_8007C2D0. Modes 1 and 3 aim the camera
 * at the target point table entry targetIndex (negating the computed
 * angles), mode 4 aims from pointA to pointB and copies pointA into the
 * camera position, mode 2 runs update_camera_mode4 on the alternate camera
 * struct, and mode 0 just runs the setup stages. Every mode ends by
 * handing a camera struct to refresh_view_camera_matrices. Afterwards the shake angle
 * at +0x24C is advanced by math_sin_double(phase) * amplitude twice (two
 * decay parameter sets), decaying the amplitude at gCameraShakeAmplitude to zero.
 */
void dispatch_camera_update(void)
{
    SBF58 *camA;
    SBF58 *camAlt;
    SBF58 *camB;
    SBF58 *camC;
    Vec3 fromPos;
    Vec3 toPos;
    void *unused;

    switch (D_8007C2D0) {
    case 0:
        apply_camera_offset();
        smooth_camera_position();
        smooth_camera_angles();
        refresh_view_camera_matrices(D_8007C140);
        break;
    case 1:
        apply_camera_offset();
        camA = &gScriptQueueState;
        smooth_camera_position();
        fromPos = camA->position;
        toPos = *gObjectTypeTable[camA->targetIndex].v;
        calc_angles_to_target(&fromPos.x, &toPos.x, &camA->targetAngles.x);
        camA->targetAngles.x = -camA->targetAngles.x;
        camA->targetAngles.y = -camA->targetAngles.y;
        smooth_camera_angles();
        camA = (SBF58 *)&camA->position;
        refresh_view_camera_matrices(camA);
        break;
    case 2:
        camAlt = (SBF58 *)gMode4Camera;
        update_camera_mode4(camAlt);
        refresh_view_camera_matrices(camAlt);
        break;
    case 3:
        apply_camera_offset();
        camB = &gScriptQueueState;
        smooth_camera_position();
        fromPos = camB->position;
        toPos = *gObjectTypeTable[camB->targetIndex].v;
        calc_angles_to_target(&fromPos.x, &toPos.x, &camB->targetAngles.x);
        camB->targetAngles.x = -camB->targetAngles.x;
        camB->targetAngles.y = -camB->targetAngles.y;
        smooth_camera_angles();
        camB = (SBF58 *)&camB->position;
        refresh_view_camera_matrices(camB);
        break;
    case 4:
        advance_mode4_camera_points();
        camC = &gScriptQueueState;
        fromPos = camC->pointA;
        toPos = camC->pointB;
        calc_angles_to_target(&fromPos.x, &toPos.x, &camC->anglesFromPoints.x);
        camC->anglesFromPoints.x = -camC->anglesFromPoints.x;
        camC->anglesFromPoints.y = -camC->anglesFromPoints.y;
        camC->position = camC->pointA;
        refresh_view_camera_matrices(&camC->position);
        break;
    }

    if (gCameraShakeAmplitude > 0.0f) {
        f64 angleBefore;
        SBF58 *cam = &gScriptQueueState;
        angleBefore = cam->shakeAngle;
        cam->shakeAngle = angleBefore + math_sin_double(gCameraShakePhase) * gCameraShakeAmplitude;
        gCameraShakeAmplitude *= *(f32 *)0x218C94;
        gCameraShakePhase += *(f32 *)0x218C98;
        if (gCameraShakeAmplitude < *(f32 *)0x218C9C) {
            gCameraShakeAmplitude = 0.0f;
        }
    }
    if (gCameraShakeAmplitude > 0.0f) {
        f64 angleBefore;
        SBF58 *cam = &gScriptQueueState;
        angleBefore = cam->shakeAngle;
        cam->shakeAngle = angleBefore + math_sin_double(gCameraShakePhase) * gCameraShakeAmplitude;
        gCameraShakeAmplitude *= *(f32 *)0x218CA0;
        gCameraShakePhase += *(f32 *)0x218CA4;
        if (gCameraShakeAmplitude < *(f32 *)0x218CA8) {
            gCameraShakeAmplitude = 0.0f;
        }
    }
}
