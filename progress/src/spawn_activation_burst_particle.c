#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void *spawn_particle();
extern char D_80036CB0[];

/**
 * Spawns a stationary particle at position (no velocity, template data
 * D_80036CB0) and, if one was allocated, sets flag bit 8 and sets both
 * duration and life to the ROM float constant at 0x216068 (read by absolute
 * address: that ROM segment is not mapped here). Called by
 * update_object_trigger when the scripted activation event fires at the
 * object's position. Returns the particle, or NULL when the pool was empty.
 */
EffectParticle *spawn_activation_burst_particle(void *position) {
    f32 lifetime;
    EffectParticle *particle;

    particle = spawn_particle(position, 0, D_80036CB0);
    if (particle != NULL) {
        lifetime = *(f32 *)0x216068;
        particle->flags |= 8;
        particle->life = lifetime;
        particle->duration = lifetime;
    }
    return particle;
}
