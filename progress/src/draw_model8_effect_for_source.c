typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec802B0140;

typedef struct {
    u8 pad0[0x54];
    Vec802B0140 position;
    u8 pad60[0x6C - 0x60];
    f32 direction[3];
    u8 pad78[0x88 - 0x78];
    f32 thirdRotation;
} EffectSource802B0140;

typedef struct {
    u8 pad00[0x18];
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    Vec802B0140 position;
    f32 scale;
    f32 matrix[12];
    s32 model;
    s32 field68;
    s32 field6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 object;
    u8 pad84[0xC];
} DrawFrame802B0140;

extern s32 D_8002C6C4;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);

/**
 * Draw this effect source as model 8. Acquires the effect object for
 * the index in D_8002C6C4; if one is available, build a draw frame at
 * the source position (+0x54) with model 8 at scale 1.0, rotation
 * (0, 0, source field at +0x88), alpha 0xFF and colour white. The
 * scale fades with the source's life via compute_life_scale(source,
 * 2.0, 0.6) (life total/remaining at +0x2C/+0x30), and the matrix is
 * built from the direction triple at +0x6C. Finally draw_object is
 * called with kinds (6, 4, -1).
 */
void draw_model8_effect_for_source(EffectSource802B0140 *source) {
    DrawFrame802B0140 drawFrame;

    drawFrame.object = acquire_object(D_8002C6C4);
    if (drawFrame.object != 0) {
        drawFrame.position = source->position;
        drawFrame.model = get_model(8, 1.0f);
        drawFrame.rotationX = drawFrame.rotationY = 0.0f;
        drawFrame.rotationZ = source->thirdRotation;
        drawFrame.field6C = 0;
        drawFrame.field68 = 0;
        drawFrame.alpha = 0xFF;
        drawFrame.scale = compute_life_scale(source, 2.0f, 0.6f);
        build_direction_matrix(source->direction, drawFrame.matrix);
        set_model_color(0xFF, 0xFF, 0xFF, 0xFF);
        draw_object(&drawFrame, 6, 4, -1);
    }
}
