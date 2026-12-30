extern char gCameraMatrix[];
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x24]; Vec3 pos; f32 pad; f32 m[3][3]; } Obj;
extern char gCameraTransform[];
extern void trace_line_mode1(Vec3 *, Vec3 *, f32);

/**
 * Traces a line forward from the camera: the local offset (0,0,k) is transformed by the camera matrix,
 * the camera position is added, and both endpoints are lowered by the same y amount. The
 * contact-camera update uses the trace result to choose a camera motion when sideways movement is
 * blocked.
 */
void trace_camera_forward_clearance(void) {
    Vec3 dir;
    Vec3 target;
    Vec3 from;
    Vec3 *pi = &dir;
    f32 (*m)[3] = (f32 (*)[3])(((char *)&gCameraMatrix));
    Obj *o;
    f32 y_offset;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = *(f32 *)0x21867C;
    target.x = pi->y * m[0][1] + pi->z * m[0][2];
    target.y = pi->y * m[1][1] + pi->z * m[1][2];
    target.z = pi->y * m[2][1] + pi->z * m[2][2];
    o = (Obj *)((char *)m - 0x34);
    y_offset = *(f32 *)0x218680;
    target.x += o->pos.x;
    target.y += o->pos.y - y_offset;
    target.z += o->pos.z;
    from = *(Vec3 *)((char *)m - 0x10);
    from.y -= y_offset;
    trace_line_mode1(&from, &target, 1.0f);
}

