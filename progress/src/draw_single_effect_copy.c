struct W3 { s32 a, b, c; };
extern s32 D_8002C794;
s32 acquire_object(s32 arg0);
s32 get_model(s32 arg0, f32 arg1);
f32 compute_life_scale(void *arg0, f32 arg1, f32 arg2);
s32 build_direction_matrix(void *arg0, void *arg1);
void set_model_color(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void draw_object(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    u8 pad0[0x18];
    f32 x, y, z;
    struct W3 pos;
    f32 scale;
    u8 matrix[0x30];
    s32 id, flags1, flags2;
    u8 alpha;
    u8 pad71[0xF];
    s32 image;
    u8 pad84[0xC];
} Fx802A9474;

/**
 * Draws a single copy of an effect at its source position (+0x54),
 * oriented by the direction at +0x6C. The copy's grey brightness is the
 * remaining/total life fraction (+0x30/+0x2C) scaled and truncated to a
 * byte, and nothing is drawn when it reaches zero. The acquired object's
 * image is advanced by the source's frame float (+0x60), the model is
 * 0x15, the Y rotation is a ROM constant, and the scale shrinks over the
 * last 5% of life via compute_life_scale.
 */
void draw_single_effect_copy(void *effectSource) {
    Fx802A9474 fx;
    f32 temp_fv0;
    s32 temp_v0;
    u8 var_s1;
    u32 temp_t;

    temp_fv0 = (*(f32 *)((u8 *)effectSource + 0x30) / *(f32 *)((u8 *)effectSource + 0x2C)) * *(f32 *)0x216408;
    temp_t = (u32)temp_fv0;
    var_s1 = temp_t;
    if (var_s1 != 0) {
        temp_v0 = acquire_object(D_8002C794);
        fx.image = temp_v0;
        if (temp_v0 != 0) {
            fx.image = (temp_v0 + ((s32)*(f32 *)((u8 *)effectSource + 0x60) * 0x10));
            fx.pos = *(struct W3 *)((u8 *)effectSource + 0x54);
            fx.id = get_model(0x15, 0);
            fx.z = 0.0f;
            fx.x = 0.0f;
            fx.flags2 = 0;
            fx.flags1 = 0;
            fx.alpha = 0xFF;
            fx.y = *(f32 *)0x216410;
            fx.scale = compute_life_scale(effectSource, 1.0f, 0.95f);
            build_direction_matrix((u8 *)effectSource + 0x6C, fx.matrix);
            set_model_color(var_s1, var_s1, var_s1, var_s1);
            draw_object(&fx, 6, 0x46, -1);
        }
    }
}
