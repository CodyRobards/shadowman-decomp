typedef struct { f32 x, y, z; } V3_C49AC;
typedef struct { u8 pad[0x18]; s32 unk18; } Sub_C49AC;
typedef struct { V3_C49AC pos; u8 pad[0x7C]; Sub_C49AC *unk88; } Obj_C49AC;
typedef struct { u8 pad[0x24]; V3_C49AC cam; f32 pad30[0]; } S75568_C49AC;
extern s32 gInputHeld;
extern Obj_C49AC *D_8004EC88[2];
extern Obj_C49AC *gAimTargets[2];
extern S75568_C49AC gCamera;
extern f32 gCameraYaw;

static inline f32 distSq_C49AC(V3_C49AC *a, V3_C49AC *b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    return x * x + y * y + z * z;
}

/**
 * Called from a camera-mode update (unless button 0x8000 is held): validates the two aim targets by
 * their sub-object state field (1 = active), copies the valid ones to D_8004EC88, picks the nearer
 * one's position, and writes the normalized yaw angle from the camera position to that target into the
 * camera yaw field at gCamera+0x1C.
 */
void update_camera_yaw_to_aim_target(void) {
    f32 __repair_pin_0 = 0.0f;
    V3_C49AC pos;
    V3_C49AC d;
    Obj_C49AC *found[2];
    Obj_C49AC *o;
    f32 angle;

    if (gInputHeld & 0x8000) {
        return;
    }
    o = gAimTargets[0];
    if (o != NULL && o->unk88->unk18 == 1) {
        found[0] = o;
        D_8004EC88[0] = o;
    } else {
        found[0] = NULL;
    }
    o = gAimTargets[1];
    if (o != NULL && o->unk88->unk18 == 1) {
        found[1] = o;
        D_8004EC88[1] = o;
    } else {
        found[1] = NULL;
    }
    if (found[0] == NULL && found[1] == NULL) {
        return;
    }
    if (found[0] != NULL && found[1] != NULL) {
        Obj_C49AC **list = gAimTargets;
        S75568_C49AC *s = &gCamera;
        V3_C49AC *a = &list[0]->pos;
        f32 x0 = a->x - s->cam.x;
        f32 y0 = a->y - s->cam.y;
        f32 z0 = a->z - s->cam.z;
        V3_C49AC *b = &gAimTargets[1]->pos;
        f32 x1 = b->x - s->cam.x;
        f32 y1 = b->y - s->cam.y;
        f32 z1 = b->z - s->cam.z;
        if (x0 * x0 + y0 * y0 + z0 * z0 < x1 * x1 + y1 * y1 + z1 * z1) {
            pos = gAimTargets[0]->pos;
        } else {
            pos = gAimTargets[1]->pos;
        }
    } else if (found[0] != NULL) {
        pos = gAimTargets[0]->pos;
    } else if (found[1] != NULL) {
        pos = gAimTargets[1]->pos;
    }
    d.x = pos.x - gCamera.cam.x;
    d.y = pos.y - gCamera.cam.y;
    d.z = pos.z - gCamera.cam.z;
    if (d.z != 0.0f) {
        angle = ((f32 (*)(f32, f32))sqrtf)(d.x, d.z) * *(f32 *)0x218458;
    } else {
        angle = (f64)(d.x * *(f32 *)0x21845C) / fabs((f64)d.x) * *(f64 *)0x218460;
    }
    while (angle < (__repair_pin_0 = 0.0f)) {
        angle += *(f32 *)0x218468;
    }
    while (angle > *(f32 *)0x21846C) {
        angle -= *(f32 *)0x21846C;
    }
    gCameraYaw = angle;
}
