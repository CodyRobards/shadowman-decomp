typedef struct {
    s32 x;
    s32 y;
    s32 z;
} AlignedEffectVec;

typedef struct {
    u8 pad0[0x54];
    AlignedEffectVec position;
    u8 pad60[0x6C - 0x60];
    u8 direction[4];
} AlignedEffectSource;

typedef struct {
    u8 pad0[0x18];
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    AlignedEffectVec position;
    f32 scale;
    u8 matrix[0x30];
    s32 model;
    s32 unused68;
    s32 unused6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 object;
    u8 pad84[0xC];
} AlignedEffectDrawFrame;

extern s32 D_8002C834;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draws one aligned effect object (model 0x1F) at the source's position,
 * using the alternate fixed yaw constant.
 * If the effect object slot named by D_8002C834 acquires successfully, it
 * builds a stack draw frame: position copied from the source, rotation
 * (0, ROM yaw constant, 0), model 0x1F frame 0, alpha 0xFF, scale from
 * compute_life_scale(source, 1.0, 0.95), and an orientation matrix built
 * from the source direction at +0x6C, then hands it to draw_object with
 * flags 2, arg 6 and model index -1. Same as draw_aligned_effect_object_1f
 * except the yaw constant is read from 0x2169A0 instead of 0x216984.
 */
void draw_aligned_effect_object_1f_alt_angle(AlignedEffectSource *source) {
    AlignedEffectDrawFrame frame;

    frame.object = acquire_object(D_8002C834);
    if (frame.object != 0) {
        frame.position = source->position;
        frame.model = get_model(0x1F, 0.0f);
        frame.rotationZ = 0.0f;
        frame.rotationX = 0.0f;
        frame.rotationY = *(f32 *)0x2169A0;
        frame.unused6C = 0;
        frame.unused68 = 0;
        frame.alpha = 0xFF;
        frame.scale = compute_life_scale(source, 1.0f, 0.95f);
        build_direction_matrix(source->direction, frame.matrix);
        draw_object(&frame, 2, 6, -1);
    }
}
