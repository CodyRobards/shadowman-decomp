typedef struct { f32 x, y, z; } Vec5290;
typedef struct {
    u8 pad0[0xC];
    Vec5290 vel;
    u8 pad18[4];
    f32 angle;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[0x2C];
} Obj5290;
typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0xC];
    s32 unk18;
} State5290;
extern State5290 gActorSlots;
extern f32 gYawMatrix[];
extern s32 gInputHeld;
extern Obj5290 gCameraMotion;
extern Obj5290 gCamera;
void build_yaw_matrix(f32);
void start_motion(void *, void *, s32, s32, s32, s32);
void restore_slot_actors(s32);
s32 any_contact_point_below_threshold(void);

static inline void rotate_vec_by_yaw_matrix(Vec5290 *v, f32 *m, Vec5290 *dst) {
    Vec5290 out;
    out.x = v->x * m[0] + v->y * m[1] + v->z * m[2];
    out.y = v->x * m[3] + v->y * m[4] + v->z * m[5];
    out.z = v->x * m[6] + v->y * m[7] + v->z * m[8];
    *dst = out;
}

/**
 * Starts motion 0x12 in slot 2 with the camera's velocity set from a fixed
 * (0, y, z) vector rotated by the camera yaw. The long-blend variant
 * (blend 0x28, plus motion word +0x22 set to 0x40) runs when an actor slot
 * is busy or input bit 0x80 is held; otherwise the short-blend variant
 * (0x14) runs when a contact point drops below the height threshold.
 * Either way the slot actors are restored afterwards.
 */
void trigger_camera_relative_motion(void) {
    Vec5290 baseVelocity;
    if (gActorSlots.unk8 != 0 || gActorSlots.unk18 != 0 || (gInputHeld & 0x80)) {
        baseVelocity.x = 0.0f;
        baseVelocity.y = *(f32 *)0x218488;
        baseVelocity.z = *(f32 *)0x21848C;
        build_yaw_matrix(gCamera.angle);
        rotate_vec_by_yaw_matrix(&baseVelocity, gYawMatrix, &gCamera.vel);
        start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
        restore_slot_actors(1);
        gCameraMotion.unk22 = 0x40;
    } else if (any_contact_point_below_threshold() != 0) {
        baseVelocity.x = 0.0f;
        baseVelocity.y = *(f32 *)0x218490;
        baseVelocity.z = *(f32 *)0x218494;
        build_yaw_matrix(gCamera.angle);
        rotate_vec_by_yaw_matrix(&baseVelocity, gYawMatrix, &gCamera.vel);
        start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x14, 2);
        restore_slot_actors(1);
    }
}
