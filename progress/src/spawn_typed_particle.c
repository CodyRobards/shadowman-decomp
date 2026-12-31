/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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
extern char D_80036D30[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x20, 0x24, 0x28, 0x2c], gap at: 0x14. */
/**
 * Spawns a particle from spawn_particle(position, velocity, template D_80036D30) and, when the pool
 * returns one, fills in its EffectParticle fields: particleType at +0x6C, drag at +0x5C, size at +0xC
 * and scale at +0x4C, lifetime at duration +0x50 and life +0x54, frame at +0x58, and the flags byte at
 * +0x72. Returns the particle, or NULL when the pool is empty. The first stores of the ROM constants
 * at 0x215BB0/0x215BB4 (and 7 to +0x6C) are overwritten by the later volatile/final stores and are
 * kept because matching requires that store shape. Callers pass drag 0.98, type 4 and a random frame
 * 1..7 (
 */
void *spawn_typed_particle(s32 position, s32 velocity, f32 drag, f32 lifetime, f32 size, s32 particleType, f32 frame, s32 flags) {
  f32 sizeCopy;
    f32 defaultLifetime;
    void *particle;
    f32 defaultScale;
    f32 firstConstant;
  sizeCopy = size;
  size = 0;

    particle = spawn_particle(position, velocity, D_80036D30);
    if (particle != NULL) {
        (*(s32 *)((s8 *)particle + 0x6C)) = 7;
        (*(f32 *)((s8 *)particle + 0x5C)) = drag;
        (*(f32 *)((s8 *)particle + 0xC)) = sizeCopy;
        firstConstant = *(f32 *)0x215BB0;
        defaultScale = firstConstant;
        defaultLifetime = defaultScale;
        defaultScale = *(f32 *)0x215BB4;
        (*(f32 *)((s8 *)particle + 0x58)) = frame;
        (*(s8 *)((s8 *)particle + 0x72)) = (s8) flags;
        { (*(f32 *)((s8 *)particle + 0x54)) = defaultLifetime; }
        { (*(f32 *)((s8 *)particle + 0x50)) = defaultLifetime; }
        (*(f32 *)((s8 *)particle + 0x4C)) = defaultScale;
        (*(volatile f32 *)((s8 *)particle + 0x4C)) = sizeCopy;
        (*(volatile f32 *)((s8 *)particle + 0x54)) = lifetime;
        (*(volatile f32 *)((s8 *)particle + 0x50)) = lifetime;
        (*(s32 *)((s8 *)particle + 0x6C)) = particleType;
    }
    return particle;
}

