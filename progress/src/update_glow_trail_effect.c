typedef struct { f32 x, y, z; } V802AE960;
typedef struct { u32 count; s32 unk4; V802AE960 pts[12]; } T802AE960;
typedef struct E802AE960 E802AE960;
typedef struct { u8 pad0[0x18]; void (*done)(E802AE960 *); } I802AE960;
struct E802AE960 {
    u8 pad0[8];
    I802AE960 *info;
    T802AE960 *trail;
    u8 pad10[0x20];
    f32 timer;
    f32 unk34;
    u8 pad38[0x1C];
    V802AE960 pos;
    u8 pad60[0xC];
    V802AE960 vel;
};
typedef struct { f32 unk0; f32 delta; } G802AE960;
extern G802AE960 gEffectFrameTimes;
f32 random_scaled(f32);
void update_effect(E802AE960 *);
void spawn_glow_particle(V802AE960 *, f32, f32, s32, s32, s32);
void spawn_scatter_particle(V802AE960 *, V802AE960 *, f32, f32, s32);

/**
 * Per-frame update of a glowing trail effect: counts down its timer and runs the shared effect update,
 * spawns a glow particle at its position every frame and occasionally a scaled-velocity scatter
 * particle, shifts its 12-point trail history and records the previous position, advances its phase
 * accumulator, and calls the info done callback once the timer reaches zero.
 */
void update_glow_trail_effect(E802AE960 *effect) {
    T802AE960 *trail = effect->trail;
    I802AE960 *info = effect->info;
    V802AE960 scatterVel;
    s32 i;

    effect->timer -= gEffectFrameTimes.delta;
    if (effect->timer <= 0.0f) {
        effect->timer = 0.0f;
    }
    update_effect(effect);
    spawn_glow_particle(&effect->pos, 2.0f, 500.0f, 0xFF, 0xF7, 0);
    if (*(f32 *)0x216750 < random_scaled(*(f32 *)0x21674C)) {
        scatterVel = effect->vel;
        scatterVel.x *= *(f32 *)0x216754;
        scatterVel.y *= *(f32 *)0x216754;
        scatterVel.z *= *(f32 *)0x216754;
        spawn_scatter_particle(&effect->pos, &scatterVel, 0.8f, 30.0f, 2);
    }
    if (trail != NULL) {
        for (i = 11; i != 0; i--) {
            trail->pts[i] = trail->pts[i - 1];
        }
        trail->pts[0].x = effect->pos.x - effect->vel.x;
        trail->pts[0].y = effect->pos.y - effect->vel.y;
        trail->pts[0].z = effect->pos.z - effect->vel.z;
        trail->count++;
        if (trail->count > 12) {
            trail->count = 12;
        }
    }
    effect->unk34 += gEffectFrameTimes.delta * *(f32 *)0x216758;
    if (effect->timer <= 0.0f) {
        if (info->done != NULL) {
            info->done(effect);
        }
    }
}

