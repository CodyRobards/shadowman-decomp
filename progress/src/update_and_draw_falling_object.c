typedef struct { f32 x, y, z; } Vec3_8029A504;
typedef struct {
    Vec3_8029A504 pos;
    u8 padC[0x10];
    f32 verticalVelocity;
    u8 pad20[4];
    Vec3_8029A504 vel;
    u8 pad30[4];
    f32 yAcceleration;
    u8 pad38[0x14];
    f32 timer;
    f32 lifeDuration;
    f32 lifeRemaining;
} Obj_8029A504;
typedef struct {
    u8 pad0[0x18];
    Vec3_8029A504 vel;
    Vec3_8029A504 pos;
    f32 unk30;
    u8 pad34[0x30];
    s32 modelId;
    s32 unk68;
    s32 unk6C;
    u8 colorByte;
    u8 pad71[0xF];
    s32 objectData;
    u8 pad84[0xC];
} Rec_8029A504;
typedef union { u32 w; u8 b[4]; } Col_8029A504;
typedef struct { u8 pad[0x14]; f32 dt; } Time_8029A504;
extern Time_8029A504 gEffectState;
f32 random_scaled(f32);
void draw_object(void *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, f32);

/* Absolute ROM float constants for this effect variant. */
#define RAND_SCALE (*(f32 *)0x215AAC)
#define RAND_BIAS (*(f32 *)0x215AB0)
#define GRAVITY_STEP (*(f32 *)0x215AB4)
#define TIMER_RATE (*(f32 *)0x215AB8)
#define COLOR_SCALE (*(f32 *)0x215ABC)
#define COLOR_LIMIT (*(f32 *)0x215AC0)

/**
 * Updates a falling effect object and draws it: the object sinks by its
 * vertical velocity (which gets a random jitter each frame), gravity
 * accumulates into vel.y, its timer counts down and its life drains to
 * zero; then, if model type 3 is available, the object is drawn with a
 * colour byte derived from the remaining life fraction.
 */
void update_and_draw_falling_object(Obj_8029A504 *obj)
{
    Rec_8029A504 drawRec;
    Col_8029A504 colorUnion;
    s32 modelId;

    obj->pos.y += obj->verticalVelocity;
    obj->verticalVelocity += (random_scaled(RAND_SCALE) + RAND_BIAS) * gEffectState.dt;
    obj->vel.y += obj->yAcceleration;
    obj->yAcceleration += gEffectState.dt * GRAVITY_STEP;
    if (obj->timer > 0.0f) {
        obj->timer -= gEffectState.dt * TIMER_RATE;
    }
    obj->lifeRemaining -= gEffectState.dt;
    if (obj->lifeRemaining <= 0.0f) {
        obj->lifeRemaining = 0.0f;
    }
    modelId = get_model(3, 0.0f);
    if (modelId != 0) {
        drawRec.pos = obj->pos;
        drawRec.modelId = modelId;
        drawRec.vel = obj->vel;
        drawRec.unk6C = 0;
        drawRec.unk68 = 0;
        drawRec.unk30 = obj->timer;
        {
            f32 lifeColorValue = obj->lifeRemaining / obj->lifeDuration * COLOR_SCALE;
            f32 colorLimit = COLOR_LIMIT;
            s32 colorInt;
            if (!(colorLimit <= lifeColorValue)) {
                colorInt = (s32)lifeColorValue;
            } else {
                colorInt = (s32)(lifeColorValue - colorLimit) | 0x80000000;
            }
            colorUnion.w = colorInt;
        }
        drawRec.colorByte = ((u8 *)&colorUnion.w)[3];
        drawRec.objectData = acquire_object(8) + 0x10;
        draw_object(&drawRec, 0, 6, 0);
    }
}
