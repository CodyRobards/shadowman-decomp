typedef struct {
    f32 x, y, z;
    u8 padC[0x18 - 0xC];
    f32 vx, vy, vz;
    u8 pad24[0x34 - 0x24];
    f32 floor;
    u8 pad38[0x4C - 0x38];
    f32 size;
    f32 unk50;
    f32 unk54;
    u8 pad58[4];
    f32 unk5C;
} Obj8029798C;
typedef struct { u8 pad[0x14]; f32 dt; } Time8029798C;
typedef struct { u8 r, g, b; } Rgb8029798C;
extern Time8029798C gEffectState;
extern Rgb8029798C gSpriteParticleColor;
extern s32 gLoadedObject;
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 acquire_object(s32);
void add_sine_wobble_to_position(void *, f32);
void spawn_droplet_particle(void *);

/**
 * Advances a gravity-driven effect particle by the frame delta: integrates its velocity, grows and
 * clamps its size, applies gravity and a sine wobble, and spawns a droplet particle when it falls past
 * its floor height. Finally draws it as a tinted sprite using object type 0x1B when that object can be
 * acquired.
 */
void update_gravity_particle(Obj8029798C *particle) {
    f32 max;
    f32 s;

    particle->x += particle->vx * gEffectState.dt;
    particle->y += particle->vy * gEffectState.dt;
    particle->z += particle->vz * gEffectState.dt;
    particle->size += gEffectState.dt * *(f32 *)0x215924;
    particle->vy += gEffectState.dt * *(f32 *)0x215928;
    max = *(f32 *)0x21592C;
    if (particle->size > max) {
        particle->size = max;
    }
    add_sine_wobble_to_position(particle, particle->unk5C);
    if (particle->y > particle->floor) {
        f32 zeroValue = 0.0f;
        particle->unk50 = zeroValue;
        particle->unk54 = zeroValue;
        spawn_droplet_particle(particle);
    }
    gLoadedObject = acquire_object(0x1B);
    if (gLoadedObject != 0) {
        s = *(f32 *)0x215930;
        spawn_sprite(particle->x, particle->y, particle->z, s, s, particle->size, gSpriteParticleColor.r, gSpriteParticleColor.g, gSpriteParticleColor.b, 0xFF, gLoadedObject);
    }
}

