typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec802B1914;

typedef struct {
    u8 pad0[0x54];
    Vec802B1914 pos;
    u8 pad60[0x6C - 0x60];
    u8 direction[4];
} Obj802B1914;

/* Stack draw frame for draw_object (same layout as EffectDrawFrame in
 * context.h, except position stays an s32 triple: the ROM loads it with
 * lw/sw, not lwc1/swc1, and matrix stays a byte array as in the
 * original matching C: typing it f32 swapped two rotation stores). */
typedef struct {
    u8 pad00[0x18];
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    Vec802B1914 position;
    f32 scale;
    u8 matrix[0x30];
    s32 model;
    s32 unused68;
    s32 unused6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 object;
    u8 pad84[0xC];
} Fx802B1914;

extern s32 D_8002C824;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draws this effect source's object once, aligned at a fixed yaw.
 * The draw frame takes the source position (+0x54, an s32 triple),
 * model 0x1E, rotation (0, fixed yaw constant, 0), full alpha, and a
 * scale from compute_life_scale(source, 1.0, 0.95); the frame matrix
 * is built from the source direction at +0x6C. Nothing is drawn when
 * acquire_object(D_8002C824) returns 0. Sibling drawers differ only in
 * model id, yaw constant and acquired-object slot.
 */
void draw_aligned_object_model_0x1e(Obj802B1914 *source) {
    Fx802B1914 frame;

    frame.object = acquire_object(D_8002C824);
    if (frame.object != 0) {
        frame.position = source->pos;
        frame.model = get_model(0x1E, 0.0f);
        frame.rotationX = 0.0f;
        frame.rotationZ = 0.0f;
        frame.rotationY = *(f32 *)0x216980;
        frame.unused6C = 0;
        frame.unused68 = 0;
        frame.alpha = 0xFF;
        frame.scale = compute_life_scale(source, 1.0f, 0.95f);
        build_direction_matrix(source->direction, frame.matrix);
        draw_object(&frame, 2, 6, -1);
    }
}
