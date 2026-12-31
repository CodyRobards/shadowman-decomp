typedef struct {
    u8 pad00[0x18];
    EffectVec rotation;
    EffectVec position;
    f32 scale;
    f32 matrix[3][3];
    u8 pad58[0x0C];
    s32 model;
    s32 unused68;
    s32 unused6C;
    u8 alpha;
    u8 pad71[0x0F];
    s32 object;
    u8 pad84[0x0C];
} EffectModelDraw;
typedef struct {
    u8 pad00[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1D];
    s8 state;
    u8 pad52[2];
    EffectVec position;
    u8 pad60[0x0C];
    EffectVec direction;
    u8 pad78[0x0C];
    EffectVec rotation;
} FadingEffectSource;
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void build_euler_matrix(void *, void *);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, f32);
extern s32 gLoadedObject;
extern s32 gEffectModelObjectId;
extern u8 gEffectColor[];

/**
 * Draws one fading effect record, by state. State 0 acquires object 0x26
 * and spawns a 48-unit sprite at the effect position, tinted with
 * gEffectColor. States 1 and 2 draw model 0x11 at the position and
 * rotation, tinted grey by the remaining/total life ratio (clamped to
 * 0xFF) with a scale of K * (1 - that ratio); the float constants at
 * 0x216694-0x2166A0 are the ROM literal pool for those factors.
 */
void draw_effect_sprite_and_model(FadingEffectSource *effect) {
    EffectModelDraw draw;
    s32 acquiredObject;
    s32 brightness;

    switch (effect->state) {
        case 0:
            acquiredObject = acquire_object(0x26);
            gLoadedObject = acquiredObject;
            if (acquiredObject != 0) {
                spawn_sprite(effect->position.x, effect->position.y, effect->position.z, 48.0f, *(f32 *)0x216694, *(f32 *)0x216698, gEffectColor[0], gEffectColor[1], gEffectColor[2], gEffectColor[3], acquiredObject);
            }
            break;
        case 1:
        case 2:
            draw.object = acquire_object(gEffectModelObjectId);
            if (draw.object != 0) {
                brightness = (s32)((effect->lifeRemaining / effect->lifeTotal) * *(f32 *)0x21669C);
                if (brightness > 0) {
                    if (brightness >= 0x100) {
                        brightness = 0xFF;
                    }
                    draw.position = effect->position;
                    draw.rotation = effect->rotation;
                    draw.model = get_model(0x11, 0.0f);
                    draw.unused6C = 0;
                    draw.unused68 = 0;
                    draw.alpha = 0xFF;
                    draw.scale = *(f32 *)0x2166A0 - ((effect->lifeRemaining / effect->lifeTotal) * *(f32 *)0x2166A0);
                    build_euler_matrix(&draw.rotation, draw.matrix);
                    set_model_color(brightness & 0xFF, brightness & 0xFF, brightness & 0xFF, brightness & 0xFF);
                    draw_object(&draw, 6, 0x46, -1);
                }
            }
            break;
    }
}
