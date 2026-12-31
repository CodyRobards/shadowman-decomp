typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec802B1AD4;

typedef struct {
    u8 pad0[0x54];
    Vec802B1AD4 pos;
    u8 pad60[0x6C - 0x60];
    u8 direction[4];
} Obj802B1AD4;

/* Stack object handed to draw_object: angles at +0x18, position at
 * +0x24, scale at +0x30, matrix at +0x34, model at +0x64, colour byte
 * at +0x70 and the acquired model list at +0x80 (see draw_object). */
typedef struct {
    u8 unk0[0x18];
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    Vec802B1AD4 position;
    f32 scale;
    u8 matrix[0x30];
    s32 model;
    s32 field68;
    s32 field6C;
    u8 color;
    u8 pad71[0xF];
    s32 modelList;
    u8 pad84[0xC];
} Fx802B1AD4;

extern s32 D_8002C7B4;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draws a single effect object once: acquires an object-list entry
 * for D_8002C7B4, and if one is available draws model 0x17 at the
 * source record's position (+0x54), aligned to its direction vector
 * (+0x6C), with only the middle rotation angle set (the ROM float
 * constant at 0x216988), colour 0xFF and a life-based scale from
 * compute_life_scale(source, 0.75, 0.95). One of a family of
 * near-identical single-draw effect variants; dispatched indirectly.
 */
void draw_single_aligned_effect_object(Obj802B1AD4 *source) {
    Fx802B1AD4 fx;

    fx.modelList = acquire_object(D_8002C7B4);
    if (fx.modelList != 0) {
        fx.position = source->pos;
        fx.model = get_model(0x17, 0.0f);
        fx.angleZ = 0.0f;
        fx.angleX = 0.0f;
        fx.angleY = *(f32 *)0x216988;
        fx.field6C = 0;
        fx.field68 = 0;
        fx.color = 0xFF;
        fx.scale = compute_life_scale(source, 0.75f, 0.95f);
        build_direction_matrix(source->direction, fx.matrix);
        draw_object(&fx, 2, 6, -1);
    }
}
