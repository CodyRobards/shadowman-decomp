typedef struct { f32 x, y, z; } Vec65B68;
typedef struct { u8 p0[4]; u16 flags; u8 p6[0x32]; } Ent65B68;
typedef struct { u8 p0[4]; s16 idx; u8 p6[0x2A]; Ent65B68 *table; } Hdr65B68;
typedef struct { u8 p0[0x78]; s32 active; u8 p7C[4]; f32 x, y, z; } Cam65B68;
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
s32 spawn_effect_at(Vec65B68 *, Vec65B68 *, void *, s32, s32, s32);
void play_indexed_sound(void *, s32);
extern char D_2179CC[];
extern s8 D_80030E58;
extern char gChannel0EffectOffset[];
extern char gChannel1EffectOffset[];
extern s32 D_800458F0;
extern Vec65B68 *gView;
extern Cam65B68 gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern Hdr65B68 gCameraMotion;
extern char gCamera[];
extern char gCameraPos[];
extern f32 gCameraMatrix[3][3];
extern Vec65B68 gAimTargetPoint;
extern s32 gAimTargets[];

static inline void rot65B68(Vec65B68 *out, f32 (*m)[3], Vec65B68 *in) {
    f32 x = in->y * m[0][1] + in->z * m[0][2];
    f32 y = in->y * m[1][1] + in->z * m[1][2];
    f32 z = in->y * m[2][1] + in->z * m[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

/**
 * Spawns this channel's aimed effect. It builds the spawn position from the camera-motion point for
 * channel 0 or 1, aims the effect at the alt-view aim point, at the channel's aim target, or straight
 * ahead of the camera, then trace-sweeps so a hit snaps the spawn point onto the struck surface. On a
 * successful spawn it starts the effect channel, clears its flag byte, sets D_80030E58 and queues
 * camera command 3; if the spawn fails it plays the fallback sound (index 0x44) at the camera
 * position.
 */
void spawn_aimed_effect_for_channel(s32 channel) {
    Vec65B68 forwardDir;
    Vec65B68 spawnPos;
    Vec65B68 velocity;
    Vec65B68 zeroOffset0;
    Vec65B68 zeroOffset1;
    f32 speed;

    setMem(&zeroOffset0, 0, 0xC);
    setMem(&zeroOffset1, 0, 0xC);
    switch (channel) {
    case 0:
        forwardDir = zeroOffset0;
        transform_motion_point(&gCameraMotion, 9, gChannel0EffectOffset, &spawnPos);
        break;
    case 1:
        forwardDir = zeroOffset1;
        transform_motion_point(&gCameraMotion, 0xD, gChannel1EffectOffset, &spawnPos);
        break;
    }
    speed = *(f32 *)0x20DEC8;
    forwardDir.x = 0.0f;
    forwardDir.y = 0.0f;
    forwardDir.z = speed;
    if (gAltViewActive != 0) {
        spawnPos = *gView;
        offset_in_view_space(&spawnPos.x, channel);
        velocity.x = gAimTargetPoint.x - spawnPos.x;
        velocity.y = gAimTargetPoint.y - spawnPos.y;
        velocity.z = gAimTargetPoint.z - spawnPos.z;
    } else if (gAimTargets[channel] != 0) {
        get_aim_direction(channel, &velocity, &spawnPos);
        velocity.x *= speed;
        velocity.y *= speed;
        velocity.z *= speed;
    } else {
        rot65B68(&velocity, gCameraMatrix, &forwardDir);
    }
    if (!(gCameraMotion.table[gCameraMotion.idx].flags & 0x20)) {
        gTraceMode = 3;
        if (D_800458F0 != 0) {
            trace_sweep(gCamera, &spawnPos, 1.0f);
        } else {
            trace_sweep(gCameraPos, &spawnPos, 1.0f);
        }
        if (gSweepState.active != 0) {
            spawnPos.x = gSweepState.x;
            spawnPos.y = gSweepState.y;
            spawnPos.z = gSweepState.z;
        }
    }
    if (spawn_effect_at(&spawnPos, &velocity, D_2179CC, 0, 0, 0) != 0) {
        f32 shakeAmount;
        init_effect_channel(channel, 1);
        set_effect_channel_flag(channel, 0);
        shakeAmount = *(f32 *)0x20DECC;
        D_80030E58 = 1;
        queue_camera_command(3, shakeAmount, shakeAmount, 0);
        return;
    }
    if (sound_effect_suppression_active() == 0) {
        func_80109DB4(1);
    }
    play_indexed_sound(gCameraPos, 0x44);
}
