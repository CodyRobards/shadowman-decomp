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

/* Pooled spirit-collect particle spawned by spawn_particle and tracked in
 * gCollectParticle (see retire_collect_particle_if_expired, whose fuller
 * copy of this layout also documents the fields): life at +0x54 counts
 * down to expiry, so zeroing it forces the particle to retire. */
typedef struct CollectParticle {
    u8 pad00[0x44];
    s32 ownedBlock;
    u8 pad48[8];
    f32 duration;
    f32 life;
    u8 pad58[0x18];
    s16 level;
    u8 kind;
    s8 state;
} CollectParticle;

extern CollectParticle *gCollectParticle;
extern s8 gFreezeUpdates;
void retire_collect_particle_if_expired(CollectParticle *);

/**
 * Force-expire the spirit-collect particle now: if one is active, clear
 * the freeze-updates flag, zero its life timer so it counts as expired,
 * and retire it through retire_collect_particle_if_expired (which frees
 * it and clears gCollectParticle). Called by the camera-mode reset path.
 */
void expire_collect_particle_now(void) {
    if (gCollectParticle != NULL) {
        gFreezeUpdates = 0;
        gCollectParticle->life = 0.0f;
        retire_collect_particle_if_expired(gCollectParticle);
    }
}
