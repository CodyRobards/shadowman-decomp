typedef struct { f32 x, y, z; } AimVec3;
/* Camera-motion entry: only the flags word (+4) is read here. */
typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } CameraMotionEntry;
/* Camera-motion header: current entry index (+4) and entry table (+0x30). */
typedef struct { u8 pad0[4]; s16 idx; u8 pad6[0x2A]; CameraMotionEntry *table; } CameraMotionHeader;
/* Result of trace_sweep: active flag (+0x78) and the swept point (+0x80). */
typedef struct { u8 pad0[0x78]; s32 active; u8 pad7C[4]; f32 x, y, z; } SweepTraceState;
void transform_motion_point(void *, s32, void *, void *);
void trace_sweep(void *, void *, f32);
void get_aim_direction(s32, void *, void *);
void offset_in_view_space(f32 *, s32);
void init_effect_channel(s32, s8);
s32 spawn_effect_at(AimVec3 *, AimVec3 *, void *, s32, s32, s32);
void play_indexed_sound(AimVec3 *, s32);
extern char D_21784C[];
extern u8 gSlotAimEffectSpawned[];
extern AimVec3 D_80036B84;
extern AimVec3 D_80036B90;
extern s32 D_800458F0;
extern AimVec3 *gView;
extern SweepTraceState gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern CameraMotionHeader gCameraMotion;
extern char gCamera[];
extern char gCameraPos[];
extern f32 gCameraMatrix[3][3];
extern AimVec3 gAimTargetPoint;
extern s32 gAimTargets[];

static inline void rotate_vec_by_camera_matrix_yz(AimVec3 *out, f32 (*m)[3], AimVec3 *in) {
    f32 x = in->y * m[0][1] + in->z * m[0][2];
    f32 y = in->y * m[1][1] + in->z * m[1][2];
    f32 z = in->y * m[2][1] + in->z * m[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

/**
 * Spawns the camera-aim effect for one slot (called with slot 0/1 by the
 * two tiny wrappers spawn_camera_aim_effect_0/spawn_camera_aim_effect_1). It works out a spawn
 * point on a camera-motion anchor and a velocity: toward the aim target
 * in alternate view, along the normalized aim direction when a target is
 * locked, otherwise straight ahead of the camera. Unless the current
 * camera-motion entry has flag 0x20, the point is collision-swept and
 * may be pulled back to the sweep result. If the effect cannot spawn it
 * plays sound 0x48 at the point instead and clears the slot flag; either
 * way it then starts the slot's effect channel.
 */
void spawn_camera_aim_effect(s32 slot) {
    AimVec3 dir;
    AimVec3 pos;
    AimVec3 vel;
    f32 speed;

    switch (slot) {
    case 0:
        dir = D_80036B84;
        transform_motion_point(&gCameraMotion, 9, &dir, &pos);
        break;
    case 1:
        dir = D_80036B90;
        transform_motion_point(&gCameraMotion, 0xD, &dir, &pos);
        break;
    }
    speed = *(f32 *)0x20DEC4;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = speed;
    if (gAltViewActive != 0) {
        pos = *gView;
        offset_in_view_space(&pos.x, slot);
        vel.x = gAimTargetPoint.x - pos.x;
        vel.y = gAimTargetPoint.y - pos.y;
        vel.z = gAimTargetPoint.z - pos.z;
    } else if (gAimTargets[slot] != 0) {
        get_aim_direction(slot, &vel, &pos);
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
    } else {
        rotate_vec_by_camera_matrix_yz(&vel, gCameraMatrix, &dir);
    }
    if (!(gCameraMotion.table[gCameraMotion.idx].flags & 0x20)) {
        gTraceMode = 3;
        if (D_800458F0 != 0) {
            trace_sweep(gCamera, &pos, 1.0f);
        } else {
            trace_sweep(gCameraPos, &pos, 1.0f);
        }
        if (gSweepState.active != 0) {
            pos.x = gSweepState.x;
            pos.y = gSweepState.y;
            pos.z = gSweepState.z;
        }
    }
    if (spawn_effect_at(&pos, &vel, D_21784C, 0, 0, 0) == 0) {
        play_indexed_sound(&pos, 0x48);
        gSlotAimEffectSpawned[slot] = 0;
    } else {
        gSlotAimEffectSpawned[slot] = 1;
    }
    init_effect_channel(slot, 1);
}
