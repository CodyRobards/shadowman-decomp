typedef struct { f32 x; f32 y; f32 z; } Vec3f;
typedef struct { u8 pad00[4]; u16 flags; u8 pad06[0x32]; } EffectEntry;
typedef struct { f32 m[16]; } EffectMatrix;
typedef struct { u8 pad00[4]; s16 entryIndex; u8 pad06[0x2A]; EffectEntry *entries; u8 pad34[0xC]; EffectMatrix *matrices; } EffectEntries;
typedef struct { u8 pad00[0x78]; s32 overridePosition; u8 pad7C[4]; Vec3f position; } EffectState;
typedef struct { u8 pad00[8]; s16 kind; u8 pad0A[0x2A]; } WeaponInfo;
typedef struct { f32 rot[3][3]; Vec3f pos; } Mtx43;
typedef struct { u8 pad00[0x34]; f32 m[12]; u8 pad64[0x2C]; } EffectParams;
typedef struct { Vec3f pos; u8 pad0C[0xC]; Vec3f angle; Vec3f eye; } CameraInfo;
extern Vec3f D_80030E5C[];
extern Vec3f gAimTargetPoint;
extern Vec3f D_20DE20;
extern Vec3f *gView;
extern s32 D_80044FB8;
extern s32 D_800458F0;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern s32 gUnderwater;
extern s32 gSlotRestoreMotionPending;
extern s32 gLevelId;
extern s32 D_80072BC8;
extern s32 D_80072BCC;
extern s32 gAimTargets[];
extern EffectEntries gCameraMotion;
extern EffectState gSweepState;
extern CameraInfo gCamera;
extern u8 gCameraPos[];
extern u8 gWeaponSpawnDefs[];
extern u8 D_21782C[];
extern WeaponInfo gLevels[];
extern f32 gCameraMatrix[3][3];
extern s8 *set_mem(s8 *, s8, s32);
extern void build_rotation_matrix(Vec3f *, Mtx43 *, Vec3f *);
extern void transform_motion_point(EffectEntries *, s32, Vec3f *, Vec3f *);
extern void trace_sweep(void *, Vec3f *, f32);
extern void get_aim_direction(s32, Vec3f *, Vec3f *);
extern void offset_in_view_space(Vec3f *, s32);
extern void call_effect_channel_handler(s32, s32);
extern void init_effect_channel(s32, s8);
extern void set_effect_channel_flag(s32, s8);
extern void spawn_effect(s32, Vec3f *, Vec3f *, f32, f32, s32);
extern s32 spawn_effect_at(Vec3f *, Vec3f *, void *, s32, s32, s32);
extern void try_spawn_capped_effect(Vec3f *, Vec3f *, s32, void *, s32);

inline static void transform_effect_direction(Vec3f *out, Vec3f *in, f32 matrix[3][3])
{
    out->x = (in->y * matrix[0][1]) + (in->z * matrix[0][2]);
    out->y = (in->y * matrix[1][1]) + (in->z * matrix[1][2]);
    out->z = (in->y * matrix[2][1]) + (in->z * matrix[2][2]);
}

inline static void transform_direction(Vec3f *out, Vec3f *in, f32 matrix[3][3])
{
    out->x = (in->x * matrix[0][0]) + (in->y * matrix[0][1]) + (in->z * matrix[0][2]);
    out->y = (in->x * matrix[1][0]) + (in->y * matrix[1][1]) + (in->z * matrix[1][2]);
    out->z = (in->x * matrix[2][0]) + (in->y * matrix[2][1]) + (in->z * matrix[2][2]);
}

/**
 * Fires the aimed weapon/effect for channel mode 0 or 1: it builds the muzzle position and direction
 * from the camera/aim state, traces a sweep, then spawns the channel effect (with a second offset
 * muzzle-flash effect on the non-special level path).
 */
void fire_aimed_effect_channel(s32 mode)
{
    Vec3f baseOffset;
    Vec3f position;
    Vec3f direction;
    Mtx43 matrix;
    Vec3f point;
    EffectParams params;
    Vec3f result;
    Vec3f effectScale;
    f32 forwardScale;
    u32 i;
    s32 spawnedEffect;
    f32 (*rot)[3];

    baseOffset.x = D_80030E5C[mode].x;
    baseOffset.y = D_80030E5C[mode].y;
    baseOffset.z = D_80030E5C[mode].z;
    switch (mode) {
    case 0:
        transform_motion_point(&gCameraMotion, 9, &baseOffset, &position);
        break;
    case 1:
        transform_motion_point(&gCameraMotion, 13, &baseOffset, &position);
        break;
    }
    if (D_80044FB8 != 0) {
        position.y += 12.0f;
    }
    forwardScale = 50.0f;
    baseOffset.x = 0.0f;
    baseOffset.y = 0.0f;
    baseOffset.z = forwardScale;
    if (gAltViewActive != 0) {
        position = *gView;
        offset_in_view_space(&position, mode);
        direction.x = gAimTargetPoint.x - position.x;
        direction.y = gAimTargetPoint.y - position.y;
        direction.z = gAimTargetPoint.z - position.z;
    } else if (gAimTargets[mode] != 0) {
        get_aim_direction(mode, &direction, &position);
        direction.x *= forwardScale;
        direction.y *= forwardScale;
        direction.z *= forwardScale;
    } else if (gUnderwater == 0) {
        rot = gCameraMatrix;
        transform_effect_direction(&direction, &baseOffset, rot);
    } else {
        point = gCamera.angle;
        point.x -= 90.0f;
        build_rotation_matrix(&point, &matrix, &gCamera.eye);
        rot = matrix.rot;
        transform_direction(&direction, &baseOffset, rot);
    }
    gSlotRestoreMotionPending = 0;
    if (gLevels[gLevelId].kind == 1) {
        init_effect_channel(mode, 2);
        set_effect_channel_flag(mode, 0);
        if (!(gCameraMotion.entries[gCameraMotion.entryIndex].flags & 0x20)) {
            gTraceMode = 3;
            if (D_800458F0 != 0) {
                trace_sweep(&gCamera, &position, 1.0f);
            } else {
                trace_sweep(gCameraPos, &position, 1.0f);
            }
            if (gSweepState.overridePosition != 0) {
                position.x = gSweepState.position.x;
                position.y = gSweepState.position.y;
                position.z = gSweepState.position.z;
            }
        }
        switch (mode) {
        case 0:
            try_spawn_capped_effect(&position, &direction, gAimTargets[0], D_21782C, 0);
            break;
        case 1:
            try_spawn_capped_effect(&position, &direction, gAimTargets[1], D_21782C, 0);
            break;
        }
        call_effect_channel_handler(4, -10000);
    } else {
        if (!(gCameraMotion.entries[gCameraMotion.entryIndex].flags & 0x20)) {
            gTraceMode = 3;
            if (D_800458F0 != 0) {
                trace_sweep(&gCamera, &position, 1.0f);
            } else {
                trace_sweep(gCameraPos, &position, 1.0f);
            }
            if (gSweepState.overridePosition != 0) {
                position.x = gSweepState.position.x;
                position.y = gSweepState.position.y;
                position.z = gSweepState.position.z;
            }
        }
        spawnedEffect = spawn_effect_at(&position, &direction, gWeaponSpawnDefs, 0, 0, 0);
        init_effect_channel(mode, 1);
        set_effect_channel_flag(mode, 0);
        if (spawnedEffect != 0) {
            set_mem((s8 *) &result, 0, sizeof(result));
            switch (mode) {
            case 0:
                point.x = -26.0f;
                point.y = 2.0f;
                point.z = 8.0f;
                break;
            case 1:
                point.x = 23.0f;
                point.y = 0.0f;
                point.z = 10.0f;
                break;
            }
            switch (mode) {
            case 0:
                transform_motion_point(&gCameraMotion, D_80072BC8, &point, &result);
                for (i = 0; i < 12; i++) {
                    params.m[i] = gCameraMotion.matrices[D_80072BC8].m[i];
                }
                break;
            case 1:
                transform_motion_point(&gCameraMotion, D_80072BCC, &point, &result);
                for (i = 0; i < 12; i++) {
                    params.m[i] = gCameraMotion.matrices[D_80072BCC].m[i];
                }
                break;
            }
            effectScale = D_20DE20;
            spawn_effect(3, &result, &effectScale, 2.0f, 0.6f, 1);
        }
    }
}
