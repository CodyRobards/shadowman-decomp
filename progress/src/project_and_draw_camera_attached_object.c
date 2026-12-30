/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

s32 project_and_draw_model(void *, s32);             /* extern */
s32 push_view_matrix(s32);                         /* extern */
s32 pop_view_matrix(s32);                         /* extern */
s32 multiply_3x4_matrices(s32 *, s32 *, s32 *); /* extern */
s32 advance_object_animation(void *);                      /* extern */
s32 update_object_rotation_matrix(void *);                      /* extern */
extern s32 gLoadedObject;
extern f32 gTransitionRadiusSq;
extern s32 gView;
extern s32 D_80072BE4;
extern s32 gUpdateFlags;
extern s32 gAltViewActive;
extern s32 gCameraMotion;
extern u8 gCameraObjectEnabled;
extern s32 gTransitionCenter;

/**
 * Twin of draw_camera_attached_object without the offset placement and texture-bank reload: when
 * camera drawing is enabled and the selected camera-motion joint frame is outside the transition
 * radius, it advances the camera-attached object's animation, projects it through the camera joint and
 * current view matrices, and draws its loaded model between push/pop of the view matrix.
 */
void project_and_draw_camera_attached_object(void *owner) {
    s32 *cameraMotion;
    void * __repair_hoisted;

    s32 *view;
    char localMatrix[0x30];
    s32 *viewMatrix;
    f32 dz;
    f32 dx;
    f32 dy;
    void *obj;
    void *jointFrame;

    if ((gUpdateFlags & 2) && ((*(s16 *)((s8 *)(cameraMotion = &gCameraMotion) + 4)) != 0xB0) && (gCameraObjectEnabled != 0) && (gAltViewActive == 0) && ((obj = (__repair_hoisted = (*(void **)((s8 *)owner + 8))), !(gTransitionRadiusSq > 0.0f)) || (jointFrame = (D_80072BE4 << 6) + (*(s32 *)((s8 *)cameraMotion + 0x40)), dx = (*(f32 *)((s8 *)jointFrame + 0x24)) - (*(f32 *)((s8 *)&gTransitionCenter + 0)), dy = (*(f32 *)((s8 *)jointFrame + 0x28)) - (*(f32 *)((s8 *)&gTransitionCenter + 4)), dz = (*(f32 *)((s8 *)jointFrame + 0x2C)) - (*(f32 *)((s8 *)&gTransitionCenter + 8)), !(((dx * dx) + (dy * dy) + (dz * dz)) < gTransitionRadiusSq)))) {
        view = &gView;
        push_view_matrix((*view) + 0x3C);
        advance_object_animation(obj);
        update_object_rotation_matrix(obj);
        multiply_3x4_matrices((*(s32 *)((s8 *)cameraMotion + 0x40)) + (D_80072BE4 << 6), obj + 0x34, localMatrix);
        viewMatrix = (*view) + 0x3C;
        multiply_3x4_matrices(viewMatrix, localMatrix, viewMatrix);
        gLoadedObject = (*(s32 *)((s8 *)obj + 0x80));
        project_and_draw_model(obj, 1);
        do { pop_view_matrix((*view) + 0x3C); } while (0);
    }
}

