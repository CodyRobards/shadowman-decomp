typedef struct { char pad[0x24]; f32 x, y, z; } CameraPos;
typedef struct {
    f32 x, y, z;
} CameraTargetVec3;

typedef struct {
    u8 pad00[8];
    struct CameraTargetObject *object;
} CameraTargetEntry;

typedef struct CameraTargetObject {
    u8 pad00[0x24];
    CameraTargetVec3 position;
    u8 pad30[4];
    f32 basis[3][3];
    u8 pad58[0x6C - 0x58];
    struct CameraTargetState *state;
} CameraTargetObject;

typedef struct CameraTargetState {
    u8 pad00[4];
    CameraTargetVec3 target;
} CameraTargetState;

extern CameraPos gCamera;
extern s32 gUnderwater;
extern s32 D_8007BE5C;
void transform_vec3(void *, void *, void *);
void set_camera_target_vectors(void *, void *);
void maybe_add_camera_shake_at_object(void *);

/**
 * Camera-target behaviour step for an object (called through a table):
 * while underwater, adds a rate-limited camera shake at the object. In a
 * nonzero camera mode, the camera target is only updated when the camera's
 * offset from the object, transformed into the object's basis at +0x34,
 * has x above the threshold float at 0x202C78 and z below zero. When the
 * gate passes (or the camera mode is zero), stores the behaviour state's
 * vector at +4 and the object's position as the camera target vectors.
 */
void maybe_set_camera_target_from_object(CameraTargetEntry *entry) {
    f32 toCamera[3];
    f32 localOffset[3];
    CameraTargetObject *object = entry->object;
    CameraTargetState *state = object->state;
    if (gUnderwater != 0) {
        maybe_add_camera_shake_at_object(entry);
    }
    if (D_8007BE5C != 0) {
        toCamera[0] = gCamera.x - object->position.x;
        toCamera[1] = gCamera.y - object->position.y;
        toCamera[2] = gCamera.z - object->position.z;
        transform_vec3(toCamera, localOffset, &object->basis[0][0]);
        if (!(localOffset[0] > *(f32 *)0x202C78) || !(localOffset[2] < 0.0f)) return;
    }
    set_camera_target_vectors(&state->target, &object->position);
}
