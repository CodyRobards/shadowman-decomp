extern char gCameraMatrix[];
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x24]; Vec3 pos; } Obj;
extern char D_80075598[];
extern s32 gTraceMode;
extern f32 trace_sweep(Vec3 *, Vec3 *, f32);

/**
 * Checks both legs of the camera's forward path (to a raised waypoint, then to the offset target) with
 * trace_sweep; 1 when clear.
 */
s32 camera_path_clear(void) {
    Vec3 offset;
    Vec3 target;
    Vec3 waypoint;
    Vec3 *pi = &offset;
    f32 (*m)[3] = (f32 (*)[3])(((char *)&gCameraMatrix));
    Obj *o;
    f32 c, zero;

    offset.x = 0.0f;
    offset.y = *(f32 *)0x21856C;
    offset.z = *(f32 *)0x218570;
    target.x = pi->y * m[0][1] + pi->z * m[0][2];
    target.y = pi->y * m[1][1] + pi->z * m[1][2];
    target.z = pi->y * m[2][1] + pi->z * m[2][2];
    c = *(f32 *)0x218574;
    zero = offset.x;
    o = (Obj *)((char *)m - 0x34);
    gTraceMode = 3;
    waypoint.x = o->pos.x;
    waypoint.z = o->pos.z;
    target.x += o->pos.x;
    target.y += o->pos.y;
    target.z += o->pos.z;
    waypoint.y = target.y;
    if (trace_sweep((Vec3 *)((char *)m - 0x10), &waypoint, c) != zero) {
        return 0;
    }
    if (trace_sweep(&waypoint, &target, c) == zero) {
        return 1;
    }
    return 0;
}

