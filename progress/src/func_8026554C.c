typedef struct { f32 x, y, z; } Vec3_6554C;
typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } Ent_6554C;
typedef struct { u8 pad0[4]; s16 idx; u8 pad6[0x2A]; Ent_6554C *ents; } Obj_6554C;
typedef struct { u8 pad0[4]; f32 m[3][3]; } Mtx_6554C;
typedef struct { u8 pad0[0x78]; s32 active; u8 pad7C[4]; Vec3_6554C pos; } Ovr_6554C;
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
extern Vec3_6554C *gView;
extern Ovr_6554C gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern Obj_6554C gCameraMotion;
extern u8 gCamera[];
extern u8 gCameraPos[];
extern Mtx_6554C D_80075598;
extern Vec3_6554C gAimTargetPoint;
extern s32 gAimTargets[];

static inline void rot_6554C(Vec3_6554C *out, Vec3_6554C *in, f32 (*m)[3]) {
    f32 x = in->y * m[0][1] + in->z * m[0][2];
    f32 y = in->y * m[1][1] + in->z * m[1][2];
    f32 z = in->y * m[2][1] + in->z * m[2][2];
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_8026554C(s32 arg0) {
    Vec3_6554C vel;
    Vec3_6554C pos;
    Vec3_6554C dir;
    f32 speed;

    switch (arg0) {
    case 0:
        transform_motion_point(&gCameraMotion, 9, gCameraAimAnchor0, &pos);
        break;
    case 1:
        transform_motion_point(&gCameraMotion, 0xD, gCameraAimAnchor1, &pos);
        break;
    }
    speed = *(f32 *)0x20DEC0;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = speed;
    if (gAltViewActive != 0) {
        pos = *gView;
        offset_in_view_space(&pos.x, arg0);
        dir.x = gAimTargetPoint.x - pos.x;
        dir.y = gAimTargetPoint.y - pos.y;
        dir.z = gAimTargetPoint.z - pos.z;
    } else if (gAimTargets[arg0] != 0) {
        get_aim_direction(arg0, &dir, &pos);
        dir.x *= speed;
        dir.y *= speed;
        dir.z *= speed;
    } else {
        {
            f32 (*m)[3] = D_80075598.m;
            Vec3_6554C *in = &vel;
            f32 x = in->y * m[0][1] + in->z * m[0][2];
            f32 y = in->y * m[1][1] + in->z * m[1][2];
            f32 z = in->y * m[2][1] + in->z * m[2][2];
            dir.x = x;
            dir.y = y;
            dir.z = z;
        }
    }
    if (!(gCameraMotion.ents[gCameraMotion.idx].flags & 0x20)) {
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
    spawn_effect_at(&pos, &dir, gCameraAimEffectDefs, 0, 0, 0);
    spawn_effect_at(&pos, &dir, gCameraAimEffectDefs + 0x120, 0, 0, 0);
    init_effect_channel(arg0, 1);
    set_effect_channel_flag(arg0, 0);
}

