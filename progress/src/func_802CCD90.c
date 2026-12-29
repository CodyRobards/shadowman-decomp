typedef struct { f32 x, y, z; } V3;
typedef struct {
    u8 pad0[0xC];
    f32 xC, x10, x14;
    s32 x18;
    u8 pad1C[8];
    f32 x24, x28, x2C;
    u8 pad30[4];
    f32 m[3][3];
} Obj;
typedef struct { u8 pad[0x30]; u8 *x30; } Cam;
typedef struct { u8 pad[8]; s32 x8; u8 padC[0xC]; s32 x18; } Flags;
typedef struct { u8 pad[4]; f32 y; u8 pad8[8]; } Ent16;
typedef struct { u8 pad[0x1C]; Ent16 *x1C; } Mdl;
typedef struct { u8 pad[8]; u16 x8; } Idx;
typedef struct { u8 pad[0x78]; s32 x78; u8 pad7C[0x10]; Mdl *x8C; Idx *x90; } Player;

#define K(a) (*(f32 *)(a))

void func_80265348(void);
void func_802CC680(void);
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802C3934(f32);
void trace_line_mode1(V3 *, V3 *, f32);
f32 fabsf(f32);
extern s16 D_80044EC6;
extern Obj gCamera;
extern Cam gCameraMotion;
extern s32 gInputHeld;
extern s32 gInputPressed;
extern Flags gActorSlots;
extern s32 D_8002DBD8;
extern f32 D_8003ACE8;
extern f32 gWaterLevel;
extern Player gSweepState;
extern Mdl *gActiveModel;
extern s32 gMotionAccum;
extern s32 gGroundContactState;
extern s32 D_80044E90;

static inline void rotYZ(V3 *out, V3 *in, f32 (*m)[3]) {
    out->x = in->y * m[0][1] + in->z * m[0][2];
    out->y = in->y * m[1][1] + in->z * m[1][2];
    out->z = in->y * m[2][1] + in->z * m[2][2];
}

void func_802CCD90(void) {
    Player *pl;
    V3 v;
    V3 w;
    f32 zero;
    f32 rad;
    f32 val;
    s32 fl;

    gCamera.x18 = 0;
    if (D_80044EC6 == 0) func_80265348();
    func_802CC680();
    if (!(gInputHeld & 1)) start_motion(&gCamera, &gCameraMotion, 0x23, 0xA, 0x8C, 2);
    if (gActorSlots.x8 != 0) {
        if (gActorSlots.x18 != 0) {
            func_802C3934(K(0x218774));
            D_8003ACE8 = K(0x218778);
        } else {
            goto common;
        }
    } else if (gActorSlots.x18 != 0) {
    common:
        fl = gInputHeld;
        if (D_8002DBD8 != 0) {
            if (!(fl & 4)) {
                if (!(fl & 8)) gInputHeld = fl | 4;
                func_802C3934(K(0x21877C));
                D_8003ACE8 = K(0x218780);
                gInputHeld = fl;
            } else {
                func_802C3934(K(0x218784));
                D_8003ACE8 = K(0x218788);
            }
        } else if (!(fl & 8)) {
            if (!(fl & 4)) gInputHeld = fl | 8;
            func_802C3934(K(0x21878C));
            D_8003ACE8 = K(0x218790);
            gInputHeld = fl;
        } else {
            func_802C3934(K(0x218794));
            D_8003ACE8 = K(0x218798);
        }
    } else {
        func_802C3934(K(0x21879C));
        D_8003ACE8 = K(0x2187A0);
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = K(0x2187A4);
    rotYZ(&w, &v, gCamera.m);
    rad = K(0x2187A8);
    zero = v.x;
    v.z = gCamera.x2C;
    v.x = gCamera.x24;
    v.y = w.y = gWaterLevel + K(0x2187AC);
    w.x += v.x;
    w.z += v.z;
    trace_line_mode1(&v, &w, rad);
    pl = &gSweepState;
    if (pl->x78 != 0) {
        gActiveModel = pl->x8C;
        if (fabsf(((Ent16 *)((u8 *)pl->x8C->x1C + (pl->x90->x8 << 4)))->y) < K(0x2187B0)) {
            w.y += K(0x2187B4);
            v.y += K(0x2187B4);
            trace_line_mode1(&v, &w, rad);
            if (pl->x78 == 0) {
                u8 *camera = gCameraMotion.x30;
                f32 distance = K(0x2187B8);
                gMotionAccum = 0;
                gCamera.xC = zero;
                gCamera.x10 = zero;
                gCamera.x14 = zero;
                *(f32 *)(camera + 0x410) = zero;
                *(f32 *)(gCameraMotion.x30 + 0x3D8) = distance;
                start_motion(&gCamera, &gCameraMotion, 0x11, 0xA, 0, 2);
                gGroundContactState = 0;
                D_80044E90 = 0;
                gCamera.x10 *= K(0x2187BC);
            }
        }
    }
    if (gInputPressed & 0x80) start_motion(&gCamera, &gCameraMotion, 0x28, 0xA, 0, 2);
}

