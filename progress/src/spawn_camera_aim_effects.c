typedef struct { f32 x, y, z; } AimVec3;
/* Camera-motion entry: only the flags word (+4) is read here. */
typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } CameraMotionEntry;
/* Camera-motion header: current entry index (+4) and entry table (+0x30). */
typedef struct { u8 pad0[4]; s16 idx; u8 pad6[0x2A]; CameraMotionEntry *table; } CameraMotionHeader;
/* Holder whose +4 member is the camera matrix (gCameraMatrix at 0x8007559C in spawn_camera_aim_effect). */
typedef struct { u8 pad0[4]; f32 m[3][3]; } CameraMatrixHolder;
/* Result of trace_sweep: active flag (+0x78) and the swept point (+0x80). */
typedef struct { u8 pad0[0x78]; s32 active; u8 pad7C[4]; AimVec3 pos; } SweepTraceState;
void transform_motion_point(void *, s32, void *, void *);
void trace_sweep(void *, void *, f32);
void get_aim_direction(s32, void *, void *);
void offset_in_view_space(f32 *, s32);
void init_effect_channel(s32, s8);
void set_effect_channel_flag(s32, s8);
void spawn_effect_at(void *, void *, void *, s32, s32, s32);
extern u8 gCameraAimEffectDefs[];
extern f32 D_0020DEC0;
extern u8 gCameraAimAnchor0[];
extern u8 gCameraAimAnchor1[];
extern s32 D_800458F0;
extern AimVec3 *gView;
extern SweepTraceState gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern CameraMotionHeader gCameraMotion;
extern u8 gCamera[];
extern u8 gCameraPos[];
extern CameraMatrixHolder gCameraTransform;
extern AimVec3 gAimTargetPoint;
extern s32 gAimTargets[];

static inline void rotate_vec_by_matrix_yz(AimVec3 *out, AimVec3 *in, f32 (*m)[3]) {
    f32 x = in->y * m[0][1] + in->z * m[0][2];
    f32 y = in->y * m[1][1] + in->z * m[1][2];
    f32 z = in->y * m[2][1] + in->z * m[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

/**
 * Spawns the pair of camera-aim effects for one slot (called with slot 0/1
 * by the two tiny wrappers at 80265514/80265530). It transforms the slot's
 * camera-motion anchor point (node 9 or 0xD) into pos, picks a velocity
 * toward the aim target in alternate view, along the locked aim direction
 * scaled by the ROM speed constant, or straight ahead of the camera,
 * collision-sweeps pos unless the current camera-motion entry has flag
 * 0x20, then spawns two effect definitions at pos/velocity and starts the
 * slot's effect channel with its flag cleared. Unlike its sister
 * spawn_camera_aim_effect it spawns unconditionally and ignores the result.
 */
void spawn_camera_aim_effects(s32 slot) {
    AimVec3 forwardVec;
    AimVec3 pos;
    AimVec3 velocity;
    f32 speed;

    switch (slot) {
    case 0:
        transform_motion_point(&gCameraMotion, 9, gCameraAimAnchor0, &pos);
        break;
    case 1:
        transform_motion_point(&gCameraMotion, 0xD, gCameraAimAnchor1, &pos);
        break;
    }
    speed = *(f32 *)0x20DEC0;
    forwardVec.x = 0.0f;
    forwardVec.y = 0.0f;
    forwardVec.z = speed;
    if (gAltViewActive != 0) {
        pos = *gView;
        offset_in_view_space(&pos.x, slot);
        velocity.x = gAimTargetPoint.x - pos.x;
        velocity.y = gAimTargetPoint.y - pos.y;
        velocity.z = gAimTargetPoint.z - pos.z;
    } else if (gAimTargets[slot] != 0) {
        get_aim_direction(slot, &velocity, &pos);
        velocity.x *= speed;
        velocity.y *= speed;
        velocity.z *= speed;
    } else {
        {
            f32 (*matrix)[3] = gCameraTransform.m;
            AimVec3 *src = &forwardVec;
            f32 x = src->y * matrix[0][1] + src->z * matrix[0][2];
            f32 y = src->y * matrix[1][1] + src->z * matrix[1][2];
            f32 z = src->y * matrix[2][1] + src->z * matrix[2][2];
            velocity.x = x;
            velocity.y = y;
            velocity.z = z;
        }
    }
    if (!(gCameraMotion.table[gCameraMotion.idx].flags & 0x20)) {
        gTraceMode = 3;
        if (D_800458F0 != 0) {
            trace_sweep(gCamera, &pos, 1.0f);
        } else {
            trace_sweep(gCameraPos, &pos, 1.0f);
        }
        if (gSweepState.active != 0) {
            pos.x = gSweepState.pos.x;
            pos.y = gSweepState.pos.y;
            pos.z = gSweepState.pos.z;
        }
    }
    spawn_effect_at(&pos, &velocity, gCameraAimEffectDefs, 0, 0, 0);
    spawn_effect_at(&pos, &velocity, gCameraAimEffectDefs + 0x120, 0, 0, 0);
    init_effect_channel(slot, 1);
    set_effect_channel_flag(slot, 0);
}
