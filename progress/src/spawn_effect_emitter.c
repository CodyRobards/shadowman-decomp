typedef struct { u8 p0[0x4C]; f32 strength; f32 field50; s32 timer; f32 field58; u8 p5[0x10]; s32 field6C; s16 field70; u8 slot; s8 mode; } EffectEmitter;
EffectEmitter *spawn_particle(s32, s32, void *);
s32 place_at_camera_anchor(s32, void *);
extern s32 D_80036C38;

/**
 * Allocates an effect emitter record from the particle pool for the given
 * camera-anchor slot and seats it at that anchor. The strength starts at
 * 10 while the update ramps it, the timer/mode fields start in the "on"
 * mode (mode 0), and returns NULL when no particle is free.
 */
EffectEmitter *spawn_effect_emitter(s32 slot) { EffectEmitter *emitter = spawn_particle(0, 0, &D_80036C38); if (emitter != NULL) { emitter->slot = slot; emitter->mode = 0; emitter->timer = 0; emitter->strength = 10.0f; emitter->field50 = 100.0f; emitter->field58 = 1.0f; emitter->field6C = 7; emitter->field70 = -1; place_at_camera_anchor(emitter->slot, emitter); } return emitter; }
