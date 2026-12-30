typedef struct { f32 x, y, z; } Vec5628;
typedef struct {
    u8 pad0[0x1C];
    f32 angle;
    u8 pad20[4];
    Vec5628 pos;
    u8 pad30[4];
    f32 matrix[3][3];
} Obj5628;
typedef struct { u8 unk0; u8 flags; } Target5628;
typedef struct {
    u8 pad0[0x78];
    s32 unk78;
    u8 pad7C[0x14];
    Target5628 *target;
} State5628;
extern State5628 gSweepState;
extern s32 gInputHeld;
extern Obj5628 gCamera;
extern u8 gCameraMotion[];
s32 func_802C4308(void);
void func_802C5290(void);
void func_802C651C(void);
void trace_line_mode1(Vec5628 *, Vec5628 *, f32);
f32 get_object_longest_edge_yaw(Target5628 *);
void start_motion(void *, void *, s32, s32, s32, s32);

static inline void rotate(Vec5628 *out, Vec5628 *in, f32 m[3][3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

void func_802C5628(void) {
    if (func_802C4308() != 0 && !(gInputHeld & 4)) {
        start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
        return;
    }
    {
        Vec5628 v;
        Vec5628 start;
        Vec5628 end;

        func_802C5290();
        func_802C651C();
        v.x = -64.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        rotate(&start, &v, gCamera.matrix);
        start.x += gCamera.pos.x;
        start.y += gCamera.pos.y;
        start.z += gCamera.pos.z;
        v.x = -64.0f;
        v.y = 0.0f;
        v.z = 80.0f;
        rotate(&end, &v, gCamera.matrix);
        end.x += gCamera.pos.x;
        end.y += gCamera.pos.y;
        end.z += gCamera.pos.z;
        trace_line_mode1(&start, &end, 1.0f);
        if (gSweepState.target == 0 || gSweepState.unk78 == 0 || !(gSweepState.target->flags & 8)) {
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
            return;
        }
        {
            f32 angle = get_object_longest_edge_yaw(gSweepState.target);
            f32 diff = fabsf(angle - gCamera.angle);

            if (diff > 360.0f) {
                diff -= 360.0f;
            }
            if (diff < 10.0f || diff > 350.0f) {
                gCamera.angle = angle;
                return;
            }
        }
    }
    start_motion(&gCamera, gCameraMotion, 0x35, 0xA, 0x1E, 2);
}
