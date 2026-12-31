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

extern s32 D_8007BE5C;
void set_camera_target_vectors(void *, void *);

/**
 * Camera-target behaviour step for an object (called through a table):
 * unless the camera mode word D_8007BE5C is nonzero, publishes the
 * behaviour state's target vector (state +4) and the object's position
 * (+0x24) as the camera target vectors, via set_camera_target_vectors.
 * The nonzero-mode gating checks live in maybe_set_camera_target_from_object.
 */
void maybe_set_camera_target_vectors_from_object(CameraTargetEntry *entry) {
    CameraTargetObject *object = entry->object;
    CameraTargetState *state = object->state;
    if (D_8007BE5C == 0) {
        set_camera_target_vectors(&state->target, &object->position);
    }
}
