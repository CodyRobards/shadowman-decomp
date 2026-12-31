typedef struct { f32 x, y, z; } Vec3CD90;
typedef struct {
    u8 pad00[0x18];
    Vec3CD90 rot;
    Vec3CD90 pos;
    f32 scale;
    f32 mtx[3][3];
    Vec3CD90 off;
    s32 model;
    s32 unk68;
    s32 unk6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 acquiredObject;
    u8 pad84[0xC];
} DrawObjCD90;
typedef struct {
    u8 pad00[0x2C];
    f32 maxTime;
    f32 time;
    u8 pad34[0x1D];
    s8 alphaMode;
    u8 pad52[2];
    Vec3CD90 pos;
    u8 pad60[0x24];
    Vec3CD90 rot;
} EffectCD90;
s32 get_model(s32, f32);
s32 acquire_object(s32);
void build_euler_matrix(Vec3CD90 *, f32 (*)[3]);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);
f32 compute_life_scale(EffectCD90 *, f32, f32);
extern s32 D_8002C644;

/**
 * Draws one lifetime effect: builds a temporary draw object from the effect's
 * position and Euler rotation, with model 0 and an acquired object. In alpha
 * mode 0 it is fully opaque and scaled by its remaining life; otherwise its
 * alpha (and a fixed scale) come from the time/maxTime constants, and it is
 * skipped when that alpha byte is zero.
 */
void draw_lifetime_effect(EffectCD90 *effect) {
    DrawObjCD90 drawObj;

    drawObj.pos = effect->pos;
    drawObj.rot = effect->rot;
    drawObj.model = get_model(0, 0.0f);
    drawObj.unk6C = 0;
    drawObj.unk68 = 0;
    if (effect->alphaMode == 0) {
        drawObj.alpha = 0xFF;
    } else {
        f32 alphaFloat = (effect->time / effect->maxTime) * *(f32 *)0x216638;
        f32 alphaWrap = *(f32 *)0x21663C;
        u32 alphaPacked;

        if (!(alphaWrap <= alphaFloat)) {
            drawObj.alpha = alphaPacked = (s32)alphaFloat;
        } else {
            drawObj.alpha = alphaPacked = (s32)(alphaFloat - alphaWrap) | 0x80000000;
        }
        if ((u8)alphaPacked == 0) {
            return;
        }
    }
    drawObj.acquiredObject = acquire_object(D_8002C644);
    if (drawObj.acquiredObject != 0) {
        if (effect->alphaMode == 0) {
            drawObj.scale = compute_life_scale(effect, 0.35f, 0.9f);
        } else {
            drawObj.scale = *(f32 *)0x216640;
        }
        build_euler_matrix(&drawObj.rot, drawObj.mtx);
        drawObj.off.x = drawObj.off.y = drawObj.off.z = 0.0f;
        set_model_color(drawObj.alpha, 0xFF, 0xFF, 0xFF);
        draw_object(&drawObj, 6, 6, -1);
    }
}
