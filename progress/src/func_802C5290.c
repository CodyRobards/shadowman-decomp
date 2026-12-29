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
void buildYawMatrix(f32);
void start_motion(void *, void *, s32, s32, s32, s32);
void restore_slot_actors(s32);
s32 func_802C54E4(void);

static inline void rotate5290(Vec5290 *v, f32 *m, Vec5290 *dst) {
    Vec5290 out;
    out.x = v->x * m[0] + v->y * m[1] + v->z * m[2];
    out.y = v->x * m[3] + v->y * m[4] + v->z * m[5];
    out.z = v->x * m[6] + v->y * m[7] + v->z * m[8];
    *dst = out;
}

void func_802C5290(void) {
    Vec5290 v;
    if (gActorSlots.unk8 != 0 || gActorSlots.unk18 != 0 || (gInputHeld & 0x80)) {
        v.x = 0.0f;
        v.y = *(f32 *)0x218488;
        v.z = *(f32 *)0x21848C;
        buildYawMatrix(gCamera.angle);
        rotate5290(&v, gYawMatrix, &gCamera.vel);
        start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
        restore_slot_actors(1);
        gCameraMotion.unk22 = 0x40;
    } else if (func_802C54E4() != 0) {
        v.x = 0.0f;
        v.y = *(f32 *)0x218490;
        v.z = *(f32 *)0x218494;
        buildYawMatrix(gCamera.angle);
        rotate5290(&v, gYawMatrix, &gCamera.vel);
        start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x14, 2);
        restore_slot_actors(1);
    }
}

