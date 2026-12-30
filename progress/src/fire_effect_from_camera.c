typedef struct { f32 x, y, z; } Vec668BC;
typedef struct { u8 p0[4]; u16 flags; u8 p6[0x32]; } Ent668BC;
typedef struct { u8 p0[4]; s16 idx; u8 p6[0x2A]; Ent668BC *table; } Hdr668BC;
typedef struct { u8 p0[0x78]; s32 active; u8 p7C[4]; f32 x, y, z; } Cam668BC;
void transform_motion_point(void *, s32, void *, void *);
void trace_sweep(void *, void *, f32);
void get_aim_direction(s32, void *, void *);
void offset_in_view_space(f32 *, s32);
void init_effect_channel(s32, s8);
s32 spawn_effect_at(Vec668BC *, Vec668BC *, void *, s32, s32, s32);
void play_indexed_sound(Vec668BC *, s32);
extern char D_21794C[];
extern Vec668BC D_20DEF0;
extern Vec668BC D_20DEFC;
extern s32 D_800458F0;
extern Vec668BC *gView;
extern Cam668BC gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern Hdr668BC gCameraMotion;
extern char gCamera[];
extern char gCameraPos[];
extern f32 gCameraMatrix[3][3];
extern Vec668BC gAimTargetPoint;
extern s32 gAimTargets[];

static inline void rot668BC(Vec668BC *out, f32 (*m)[3], Vec668BC *in) {
    f32 x = in->y * m[0][1] + in->z * m[0][2];
    f32 y = in->y * m[1][1] + in->z * m[1][2];
    f32 z = in->y * m[2][1] + in->z * m[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

/**
 * Fires the effect projectile for one camera effect channel (0 or 1): transforms the channel's muzzle
 * offset through the camera motion to find the spawn position, then picks a velocity - toward the aim
 * target from the offset view position in alt view, along the computed aim direction scaled by the
 * projectile speed when the channel has an aim target, or the camera's forward direction rotated by
 * the camera matrix scaled by that speed otherwise. Unless the current camera-motion entry has flag
 * 0x20 set, it trace-sweeps from the camera and uses the sweep hit point as the spawn position when
 * the sweep
 */
void fire_effect_from_camera(s32 channel) {
    Vec668BC dir;
    Vec668BC pos;
    Vec668BC vel;
    Vec668BC muzzleOffset0 = D_20DEF0;
    Vec668BC muzzleOffset1 = D_20DEFC;
    f32 speed;

    switch (channel) {
    case 0:
        dir = muzzleOffset0;
        transform_motion_point(&gCameraMotion, 9, &dir, &pos);
        break;
    case 1:
        dir = D_20DEFC;
        transform_motion_point(&gCameraMotion, 0xD, &dir, &pos);
        break;
    }
    speed = *(f32 *)0x20DF08;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = speed;
    if (gAltViewActive != 0) {
        pos = *gView;
        offset_in_view_space(&pos.x, channel);
        vel.x = gAimTargetPoint.x - pos.x;
        vel.y = gAimTargetPoint.y - pos.y;
        vel.z = gAimTargetPoint.z - pos.z;
    } else if (gAimTargets[channel] != 0) {
        get_aim_direction(channel, &vel, &pos);
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
    } else {
        rot668BC(&vel, gCameraMatrix, &dir);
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
    if (spawn_effect_at(&pos, &vel, D_21794C, 0, 0, 0) == 0) {
        play_indexed_sound(&pos, 0x48);
    }
    init_effect_channel(channel, 1);
}
