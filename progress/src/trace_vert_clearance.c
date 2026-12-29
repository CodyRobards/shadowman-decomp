typedef struct { f32 x, y, z; } V3_CA6E0;
typedef struct { u8 pad[0x1C]; f32 unk1C; } S_80075568_CA6E0;
typedef struct { u8 pad[0x78]; s32 unk78; } S_8006A510_CA6E0;
extern S_80075568_CA6E0 gCamera;
extern S_8006A510_CA6E0 gSweepState;
extern f32 gYawMatrix[3][3];
extern s32 gTraceMode;
void buildYawMatrix(f32);
f32 func_802401D0(V3_CA6E0 *, V3_CA6E0 *, f32);

static inline void xform_CA6E0(V3_CA6E0 *out, V3_CA6E0 *in) {
    out->x = gYawMatrix[0][0] * in->x + gYawMatrix[0][1] * in->y + gYawMatrix[0][2] * in->z;
    out->y = gYawMatrix[1][0] * in->x + gYawMatrix[1][1] * in->y + gYawMatrix[1][2] * in->z;
    out->z = gYawMatrix[2][0] * in->x + gYawMatrix[2][1] * in->y + gYawMatrix[2][2] * in->z;
}

f32 trace_vert_clearance(V3_CA6E0 *arg0) {
    V3_CA6E0 pos;
    V3_CA6E0 low;
    V3_CA6E0 off;
    f32 y;
    f32 h;
    f32 result;

    buildYawMatrix(gCamera.unk1C);
    y = *(f32 *)0x2185FC;
    off.y = y;
    off.x = *(f32 *)0x2185F8;
    off.z = *(f32 *)0x218600;
    xform_CA6E0(&pos, &off);
    pos.x += arg0->x;
    pos.y += arg0->y;
    pos.z += arg0->z;
    h = *(f32 *)0x218604;
    low.x = pos.x;
    low.y = pos.y - h;
    low.z = pos.z;
    gTraceMode = 3;
    func_802401D0(&pos, &low, 5.0f);
    if (gSweepState.unk78 == 0) {
        buildYawMatrix(gCamera.unk1C);
        off.x = *(f32 *)0x218608;
        off.y = y;
        off.z = *(f32 *)0x21860C;
        xform_CA6E0(&pos, &off);
        pos.x += arg0->x;
        pos.y += arg0->y;
        pos.z += arg0->z;
        low.x = pos.x;
        low.y = pos.y - h;
        low.z = pos.z;
        result = func_802401D0(&pos, &low, 15.0f);
        if (gSweepState.unk78 == 0) {
            return result;
        }
    }
    return *(f32 *)0x218610;
}
