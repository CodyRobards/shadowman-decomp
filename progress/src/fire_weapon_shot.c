typedef struct { f32 x, y, z; } Vec65F64;
typedef struct { u8 p0[4]; u16 flags; u8 p6[0x32]; } Ent65F64;
typedef struct { u8 p0[4]; s16 idx; u8 p6[0x2A]; Ent65F64 *table; } Hdr65F64;
typedef struct { u8 p0[0x78]; s32 active; u8 p7C[4]; f32 x, y, z; } Cam65F64;
void setMem(void *, s32, s32);
s32 sound_effect_suppression_active(void);
s32 func_80109DB4(s32);
s32 queue_camera_command(s32, f32, f32, s32);
void transform_motion_point(void *, s32, void *, void *);
void trace_sweep(void *, void *, f32);
void get_aim_direction(s32, void *, void *);
void offset_in_view_space(f32 *, s32);
void init_effect_channel(s32, s32);
void set_effect_channel_flag(s32, s32);
s32 spawn_effect_at(Vec65F64 *, Vec65F64 *, void *, s32, s32, s32);
void play_indexed_sound(void *, s32);
extern char D_2179AC[];
extern s8 gPendingShotEffectFlag;
extern char gCameraMotionPoint9Offset[];
extern char gCameraMotionPoint13Offset[];
extern s32 D_800458F0;
extern Vec65F64 *gView;
extern Cam65F64 gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern Hdr65F64 gCameraMotion;
extern char gCamera[];
extern char gCameraPos[];
extern f32 gCameraMatrix[3][3];
extern Vec65F64 gAimTargetPoint;
extern s32 gAimTargets[];

static inline void rot65F64(Vec65F64 *out, f32 (*m)[3], Vec65F64 *in) {
    f32 x = in->y * m[0][1] + in->z * m[0][2];
    f32 y = in->y * m[1][1] + in->z * m[1][2];
    f32 z = in->y * m[2][1] + in->z * m[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

/**
 * Fires the weapon effect for weaponIndex (0 or 1): starts from that weapon's muzzle point on the
 * camera-motion track, aims along the alt-view target, the current aim target, or straight ahead,
 * sweep-traces to correct the origin unless the motion entry forbids it, and spawns the shot effect.
 * On success it starts the effect channel, marks the shot fired and queues camera recoil; on failure
 * it plays the shot sound instead.
 */
void fire_weapon_shot(s32 weaponIndex) {
    Vec65F64 dir;
    Vec65F64 pos;
    Vec65F64 vel;
    Vec65F64 first;
    Vec65F64 second;
    f32 speed;

    setMem(&first, 0, 0xC);
    setMem(&second, 0, 0xC);
    switch (weaponIndex) {
    case 0:
        dir = first;
        transform_motion_point(&gCameraMotion, 9, gCameraMotionPoint9Offset, &pos);
        break;
    case 1:
        dir = second;
        transform_motion_point(&gCameraMotion, 0xD, gCameraMotionPoint13Offset, &pos);
        break;
    }
    speed = *(f32 *)0x20DEDC;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = speed;
    if (gAltViewActive != 0) {
        pos = *gView;
        offset_in_view_space(&pos.x, weaponIndex);
        vel.x = gAimTargetPoint.x - pos.x;
        vel.y = gAimTargetPoint.y - pos.y;
        vel.z = gAimTargetPoint.z - pos.z;
    } else if (gAimTargets[weaponIndex] != 0) {
        get_aim_direction(weaponIndex, &vel, &pos);
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
    } else {
        rot65F64(&vel, gCameraMatrix, &dir);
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
    if (spawn_effect_at(&pos, &vel, D_2179AC, 0, 0, 0) != 0) {
        f32 temp;
        init_effect_channel(weaponIndex, 1);
        set_effect_channel_flag(weaponIndex, 0);
        temp = *(f32 *)0x20DEE0;
        gPendingShotEffectFlag = 1;
        queue_camera_command(3, temp, temp, 0);
        return;
    }
    if (sound_effect_suppression_active() == 0) {
        func_80109DB4(1);
    }
    play_indexed_sound(gCameraPos, 0x47);
}
