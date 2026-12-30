typedef struct { f32 x, y, z; } Vec3_5B44;
typedef struct {
    u8 pad0[0xC];
    f32 unkC, unk10, unk14;
    u8 pad18[4];
    f32 unk1C;
    u8 pad20[4];
    Vec3_5B44 pos;
    u8 pad30[4];
    f32 m[3][3];
} Rec_5B44;
typedef struct { u8 pad0; u8 unk1; } Obj_5B44;
typedef struct { u8 pad0[0x78]; s32 unk78; u8 pad7C[0x14]; Obj_5B44 *unk90; } Glob_5B44;
void start_motion(void *, void *, s32, s32, s32, s32);
s32 camera_motion_frame_before_limit(void);
void spawn_camera_event_effects(void);
void trigger_camera_relative_motion(void);
void trace_line_mode1(Vec3_5B44 *, Vec3_5B44 *, f32);
f32 get_object_longest_edge_yaw(Obj_5B44 *);
extern s32 gInputHeld;
extern Glob_5B44 gSweepState;
extern char gCameraMotion[];
extern Rec_5B44 gCamera;

void update_camera_motion_from_trace(void) {
    Vec3_5B44 v;
    Vec3_5B44 out;
    Vec3_5B44 *src;
    f32 (*m)[3];
    Rec_5B44 *rec;
    Obj_5B44 *obj;
    f32 k;
    f32 x;

    if (camera_motion_frame_before_limit() != 0 && !(gInputHeld & 1)) {
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);return;}
    {
        spawn_camera_event_effects();
        trigger_camera_relative_motion();
        src = &v;
        k = *(f32 *)0x2184C4;
        v.x = 0.0f;
        v.y = k;
        v.z = *(f32 *)0x2184C8;
        m = gCamera.m;
        out.x = src->y * m[0][1] + src->z * m[0][2];
        out.y = src->y * m[1][1] + src->z * m[1][2];
        out.z = src->y * m[2][1] + src->z * m[2][2];
        rec = &gCamera;
        out.x += rec->pos.x;
        out.y += rec->pos.y;
        out.z += rec->pos.z;
        x = v.x;
        v = rec->pos;
        v.y += k;
        trace_line_mode1(&v, &out, 5.0f);
        obj = gSweepState.unk90;
        if (obj == 0 || gSweepState.unk78 == 0) {
            rec->unkC = x;
            rec->unk10 = x;
            rec->unk14 = x;
            start_motion(rec, gCameraMotion, 0x36, 0xA, 0x1E, 2);
            return;
        } else if (obj->unk1 & 8) {
            goto angle;
        }
    }
normal:
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
    return;
angle:
    rec->unk1C = get_object_longest_edge_yaw(obj);
}


