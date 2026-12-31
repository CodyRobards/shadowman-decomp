typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad0[0x2C];
    f32 field2C;
    f32 field30;
    u8 pad34[0x54 - 0x34];
    Vec3 pos;
    u8 pad60[0x6C - 0x60];
    f32 direction[3];
} Obj802B0488;

/* Stack object handed to draw_object: angles at +0x18, position at
 * +0x24, scale at +0x30, matrix at +0x34, model at +0x64, colour byte
 * at +0x70 and the model list at +0x80 (see draw_object). */
typedef struct {
    u8 pad0[0x18];
    f32 angle0;
    f32 angle1;
    f32 angle2;
    Vec3 position;
    f32 scale;
    u8 matrix[0x30];
    s32 model;
    s32 field68;
    s32 field6C;
    u8 color;
    u8 pad71[0xF];
    s32 modelList;
    u8 pad84[0xC];
} Fx802B0488;

extern s32 D_8002C7B4;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draws a temporary object once: acquires an object-list entry, and if
 * one is available draws model 0x17 at the source object's position,
 * aligned to its direction vector, with only the middle angle set (the
 * ROM float constant at 0x216864), colour 0xFF and a scale from
 * compute_life_scale().
 */
void draw_object_aligned_to_direction(Obj802B0488 *obj) {
    Fx802B0488 fx;

    fx.modelList = acquire_object(D_8002C7B4);
    if (fx.modelList != 0) {
        fx.position = obj->pos;
        fx.model = get_model(0x17, 0.0f);
        fx.angle2 = 0.0f;
        fx.angle0 = 0.0f;
        fx.angle1 = *(f32 *)0x216864;
        fx.field6C = 0;
        fx.field68 = 0;
        fx.color = 0xFF;
        fx.scale = compute_life_scale(obj, 1.0f, 0.95f);
        build_direction_matrix(obj->direction, fx.matrix);
        draw_object(&fx, 2, 4, -1);
    }
}
