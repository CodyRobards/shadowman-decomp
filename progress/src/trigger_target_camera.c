typedef struct { f32 x, y, z; } V3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x10];
    f32 rotY;
    f32 pad20;
    V3 pos;
    f32 pad30;
    f32 mtx[3][3];
    u8 pad58[0x26];
    u16 flags;
} Obj802C1034;

typedef struct {
    u8 pad0[8];
    Obj802C1034 *obj;
    u8 padC[8];
    s16 id;
} Arg802C1034;

extern f32 sqrtf(f32, f32);
extern f32 fabsf(f32);
extern f64 atan2_double_value(f64, f64);
extern void send_channel_stop_message(void);
extern s32 receive_reply_is_zero(void *);
extern void update_object_rotation_matrix(void *);
extern void evaluate_animation_set(void *, void *);
extern void update_active_camera(void);
extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern f32 gAimConeHalfAngle;
extern s32 gCameraTargetFound;
extern s32 gCameraTargetActorId;
extern V3 gCameraTargetOffset;
extern s8 gBeamActiveFlag;
extern u8 gCameraMotion[];
extern Obj802C1034 gCamera;
extern f32 gCameraTargetYawOffset;
extern void *D_8007BE78;
extern u8 gSaveMenuState[];

static inline void mtxmul(V3 *out, f32 (*m)[3], V3 *v) {
    out->x = v->x * m[0][0] + v->y * m[0][1] + v->z * m[0][2];
    out->y = v->x * m[1][0] + v->y * m[1][1] + v->z * m[1][2];
    out->z = v->x * m[2][0] + v->y * m[2][1] + v->z * m[2][2];
}

/**
 * Camera trigger for the currently selected target actor: if that actor (by id, and not a flagged
 * 0x27) is within range of the camera and inside the aim cone in yaw, it marks the target active,
 * snaps or aims the camera at the actor's offset position depending on its id (0x220/0x221/0x206
 * special cases), and starts the associated camera motion.
 */
void trigger_target_camera(Arg802C1034 *arg0) {
    V3 *__base_D_80045680;
    V3 d;
    V3 r;
    V3 off;
    Obj802C1034 *o;
    Obj802C1034 *cam;
    f32 yawDiff;
    f32 fullTurn;
    s32 prevCamMode;
    s16 id;

    id = arg0->id;
    if (id != gCameraTargetActorId) return;
    if (gCameraSlotCounter >= 3) return;
    o = arg0->obj;
    if (id == 0x27 && (o->flags & 0x1000)) return;
    __base_D_80045680 = &gCameraTargetOffset;
    mtxmul(&off, o->mtx, __base_D_80045680);
    cam = &gCamera;
    d.x = o->pos.x + off.x - cam->pos.x;
    d.y = o->pos.y + off.y - cam->pos.y;
    d.z = o->pos.z + off.z - cam->pos.z;
    if (!(d.x * d.x + d.y * d.y + d.z * d.z <= *(f32 *)0x218288)) return;
    d.x = o->x - cam->pos.x;
    d.z = o->z - cam->pos.z;
    r.y = sqrtf(d.x, d.z) * *(f32 *)0x21828C;
    yawDiff = fabsf(cam->rotY - r.y);
    fullTurn = *(f32 *)0x218290;
    if (fullTurn < yawDiff) yawDiff -= fullTurn;
    if (yawDiff < gAimConeHalfAngle || fullTurn - gAimConeHalfAngle < yawDiff) {
        gCameraTargetFound = 1;
        D_8007BE78 = arg0;
        receive_reply_is_zero(gSaveMenuState);
        send_channel_stop_message();
        if (gCameraTargetActorId == 0x220) {
            cam->rotY = o->rotY - *(f32 *)0x218294;
            cam->pos.x = o->pos.x + off.x;
            cam->pos.y = o->pos.y + off.y;
            gBeamActiveFlag = 0;
            cam->pos.z = o->pos.z + off.z;
            return;
        }
        prevCamMode = gCameraSlotCounter;
        gCameraSnapFrames = 1;
        gCameraSlotCounter = 5;
        gSavedCameraSlotCounter = prevCamMode;
        if (gCameraTargetActorId == 0x221) {
            cam->pos.x = o->pos.x + off.x;
            cam->pos.z = o->pos.z + off.z;
            update_object_rotation_matrix(cam);
            evaluate_animation_set(cam, gCameraMotion);
            gCameraSlotCounter = 8;
        } else {
            if (gCameraTargetActorId != 0x206) {
                cam->pos.x = o->pos.x + off.x;
                cam->pos.z = o->pos.z + off.z;
            }
            d.x = o->x - cam->pos.x;
            d.z = o->z - cam->pos.z;
            cam->rotY = atan2_double_value(d.x, d.z) * *(f64 *)0x218298;
            cam->rotY = cam->rotY + gCameraTargetYawOffset;
            update_object_rotation_matrix(cam);
            evaluate_animation_set(cam, gCameraMotion);
        }
        update_active_camera();
    }
}
