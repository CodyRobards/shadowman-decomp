extern float gEffectFrameTimes[2];
#define gEffectDelta gEffectFrameTimes[1]
s32 build_euler_rotation_matrix();
s32 draw_object();
s32 acquire_object();
s32 get_model();
typedef struct { s32 a, b, c; } Words3;
typedef struct { s8 p[8]; s32 field; s8 q[4]; } Rec16;
extern Rec16 gModelTable[];
typedef struct {
    s8 pad0[0x18];
    f32 f18, f1C, f20;
    Words3 w24;
    f32 f30;
    s32 x34;
    s8 pad38[0x2C];
    s32 x64, x68, x6C;
    u8 x70;
    s8 pad71[0xF];
    s32 x80;
    s8 pad84[0xC];
} Frame;

/**
 * Decrements the effect state's timer at +0x54 by the frame delta (clamped at zero), then, if the
 * effect's model object can be acquired, builds a draw frame at the state's position/scale with its
 * rotation matrix and draws the model via draw_object.
 */
void update_and_draw_effect_model(void *effectState) {
    Frame frame;
    f32 remainingTime;
    s32 acquiredObject;

    remainingTime = *(f32 *)((s8 *)effectState + 0x54) - gEffectDelta;
    *(f32 *)((s8 *)effectState + 0x54) = remainingTime;
    if (remainingTime <= 0.0f) {
        *(f32 *)((s8 *)effectState + 0x54) = 0.0f;
    }
    acquiredObject = acquire_object(gModelTable[*(s32 *)((s8 *)effectState + 0x6C)].field);
    frame.x80 = acquiredObject;
    if (acquiredObject != 0) {
        frame.w24 = *(Words3 *)effectState;
        frame.f20 = 0.0f;
        frame.f1C = 0.0f;
        frame.f18 = 0.0f;
        frame.f30 = *(f32 *)((s8 *)effectState + 0x4C);
        frame.x70 = 0xFF;
        frame.x64 = get_model(*(s32 *)((s8 *)effectState + 0x6C), *(s32 *)((s8 *)effectState + 0x58));
        frame.x6C = 0;
        frame.x68 = 0;
        build_euler_rotation_matrix((s8 *)effectState + 0x24, &frame.x34);
        draw_object(&frame, 2, 6, 0);
    }
}

