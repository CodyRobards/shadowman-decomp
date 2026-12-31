typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3Words;

typedef struct {
    u8 pad0[0x54];
    Vec3Words position54;
    u8 pad60[0x6C - 0x60];
    u8 direction6C[4];
} SourceObject802B0A54;

typedef struct {
    u8 unk0[0x18];
    f32 angleX18;
    f32 angleY1C;
    f32 angleZ20;
    Vec3Words position24;
    f32 scale30;
    u8 matrix34[0x30];
    s32 model64;
    s32 unk68;
    s32 unk6C;
    u8 byteAt70;
    u8 pad71[0xF];
    s32 modelList80;
    u8 pad84[0xC];
} DrawObject802B0A54;

extern s32 D_8002C7B4;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draws a single effect model at a source object's position. It acquires an
 * object from D_8002C7B4; if one is available it fills a stack draw-object
 * (see draw_object) with the source position (+0x54), model 0x17 from
 * get_model, zero angles, a pooled constant at +0x1C, byte 0xFF at +0x70, and
 * a life-based scale from compute_life_scale(source, 0.45, 0.85) at +0x30.
 * It then builds the orientation matrix at +0x34 from the direction vector
 * stored at source+0x6C and draws with flags 2, argument 6, model index -1.
 * Dispatched indirectly (no direct callers found).
 */
void draw_single_effect_model(SourceObject802B0A54 *sourceObj) {
    DrawObject802B0A54 fx;

    fx.modelList80 = acquire_object(D_8002C7B4);
    if (fx.modelList80 != 0) {
        fx.position24 = sourceObj->position54;
        fx.model64 = get_model(0x17, 0.0f);
        fx.angleZ20 = 0.0f;
        fx.angleX18 = 0.0f;
        fx.angleY1C = *(f32 *)0x2168B8;
        fx.unk6C = 0;
        fx.unk68 = 0;
        fx.byteAt70 = 0xFF;
        fx.scale30 = compute_life_scale(sourceObj, 0.45f, 0.85f);
        build_direction_matrix(sourceObj->direction6C, fx.matrix34);
        draw_object(&fx, 2, 6, -1);
    }
}
