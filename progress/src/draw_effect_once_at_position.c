typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3s;

typedef struct {
    u8 pad0[0x54];
    Vec3s position;
    u8 pad60[0x6C - 0x60];
    u8 direction[4];
} EffectSourceOnce;

typedef struct {
    u8 unk0[0x18];
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    Vec3s position;
    f32 scale;
    u8 matrix[0x30];
    s32 model;
    s32 field68;
    s32 field6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 object;
    u8 pad84[0xC];
} EffectDrawFrameOnce;

extern s32 D_8002C7B4;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draw a single copy of this effect's model: acquire the object named
 * by D_8002C7B4, and if one is available build a draw frame at the
 * source position (+0x54) with model 0x17, rotation (0, the constant
 * at 0x21690C, 0), scale from compute_life_scale(source, 0.45, 0.85)
 * and a direction matrix built from the source direction bytes at
 * +0x6C, then draw it once with draw_object(frame, 2, 6, -1) at full
 * alpha (0xFF).
 */
void draw_effect_once_at_position(EffectSourceOnce *source) {
    EffectDrawFrameOnce frame;

    frame.object = acquire_object(D_8002C7B4);
    if (frame.object != 0) {
        frame.position = source->position;
        frame.model = get_model(0x17, 0.0f);
        frame.rotZ = 0.0f;
        frame.rotX = 0.0f;
        frame.rotY = *(f32 *)0x21690C;
        frame.field6C = 0;
        frame.field68 = 0;
        frame.alpha = 0xFF;
        frame.scale = compute_life_scale(source, 0.45f, 0.85f);
        build_direction_matrix(source->direction, frame.matrix);
        draw_object(&frame, 2, 6, -1);
    }
}
