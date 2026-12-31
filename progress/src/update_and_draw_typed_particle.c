typedef struct {
    f32 x, y, z;
    f32 unk0C;
    u8 pad10[8];
    f32 vx, vy, vz;
    u8 pad24[0x28];
    f32 size;
    f32 maxLife;
    f32 life;
    f32 frame;
    s32 unk5C;
    u8 pad60[0xC];
    s32 type;
    u8 pad70[2];
    u8 flags;
} P_BA98;
typedef struct { u8 pad0[0x14]; f32 dt; } T_BA98;
typedef struct { u8 b[0x10]; } E_BA98;
extern T_BA98 gEffectState;
extern u8 gEffectColor[];
extern E_BA98 *gLoadedObject;
s32 get_particle_frame_count(s32);
E_BA98 *acquire_object(s32);
void apply_drag(void *, s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, void *);

/**
 * Typed-particle step (invoked through the particle update table):
 * integrates position with velocity*dt, applies drag, applies gravity
 * unless flag bit 0 (no-gravity) is set, shrinks size with remaining life
 * and counts life down. Then acquires the particle's object by type; if
 * the current frame is past the type's frame count the particle retires
 * (life = 0), otherwise its sprite frame is spawned with the effect colour.
 */
void update_and_draw_typed_particle(P_BA98 *particle) {
    s32 frameIndex;

    particle->x += particle->vx * gEffectState.dt;
    particle->y += particle->vy * gEffectState.dt;
    particle->z += particle->vz * gEffectState.dt;
    apply_drag(particle, particle->unk5C);
    if (!(particle->flags & 1)) {
        particle->vy -= gEffectState.dt * *(f32 *)0x215BB8;
    }
    particle->size = particle->life / particle->maxLife * particle->unk0C;
    particle->life -= gEffectState.dt;
    if (particle->life <= 0.0f) {
        particle->life = 0.0f;
    }
    gLoadedObject = acquire_object(particle->type);
    if (gLoadedObject != NULL) {
        (void)&frameIndex;
        frameIndex = particle->frame;
        if (frameIndex >= get_particle_frame_count(particle->type)) {
            particle->life = 0.0f;
            return;
        }
        if (gLoadedObject != NULL) {
            spawn_sprite(particle->x, particle->y, particle->z, particle->size, particle->size, *(f32 *)0x215BBC,
                          gEffectColor[0], gEffectColor[1], gEffectColor[2], gEffectColor[3],
                          &gLoadedObject[frameIndex]);
        }
    }
}
