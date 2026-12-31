f32 random_offset(f32);
void *spawn_particle(void *, void *, void *);
void *alloc_zeroed_block(s32, s32, s32);
void *spawn_particle_with_random_velocity(f32 *);
extern s32 D_80036CC0;

typedef struct {
    u32 count;
    void **items;
} ParticleList;

/* Particle spawned for a burst at `position`; see spawn_particle. */
typedef struct {
    u8 pad_0[0xC];
    f32 duration;
    u8 pad_10[0x14];
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    u8 pad_30[0x14];
    ParticleList *scatterList;
    u8 pad_48[4];
    f32 height;
    f32 scaleX;
    f32 scaleY;
    u8 pad_58[0x1B];
    s8 flag73;
} BurstParticle;

/* The raw 0x215Dxx addresses below are float constants in a segment that is
 * not split yet, so they stay as literal addresses for now. */
void *spawn_particle_scatter(void *position, f32 amount) {
    BurstParticle *particle;
    ParticleList *list;
    u32 count;
    u32 i;
    f32 vec[3];
    f32 scale;
    f32 height;
    f32 limit;
    f32 range;
    f32 offset;
    f32 zero;

    particle = spawn_particle(position, 0, &D_80036CC0);
    if (particle != NULL) {
        scale = *(f32 *)0x215D60;
        height = *(f32 *)0x215D64;
        limit = *(f32 *)0x215D68;
        particle->flag73 = 0;
        particle->duration = amount;
        particle->scaleX = scale;
        particle->scaleY = scale;
        particle->height = height;
        particle->velocityX = particle->velocityY = particle->velocityZ = 0.0f;
        /* `amount` also drives the scatter count: below the limit it is the
         * count itself; at or above it the sign-bit trick forces the
         * 20-particle clamp below (and the alternate height). */
        if (!(limit <= amount)) {
            count = (s32)amount;
        } else {
            count = (s32)(amount - limit);
            count = count | 0x80000000;
        }
        if (count > 20) {
            count = 20;
            particle->height = *(f32 *)0x215D6C;
        }
        particle->scatterList = alloc_zeroed_block(count * 4 + 8, 2, 0);
        if (particle->scatterList != NULL) {
            i = 0;
            list = particle->scatterList;
            list->items = (void **)(list + 1);
            list->count = count;
            if (count != 0) {
                range = *(f32 *)0x215D70;
                do { do { do { zero = 0.0f; } while (0); } while (0); } while (0);
                offset = *(f32 *)0x215D74;
                do {
                    vec[0] = random_offset(range);
                    vec[1] = random_offset(range);
                    vec[2] = random_offset(range);
                    if (vec[0] < zero) {
                        vec[0] -= offset;
                    } else {
                        vec[0] += offset;
                    }
                    if (vec[1] < zero) {
                        vec[1] -= offset;
                    } else {
                        vec[1] += offset;
                    }
                    if (vec[2] < zero) {
                        vec[2] -= offset;
                    } else {
                        vec[2] += offset;
                    }
                    list->items[i] = spawn_particle_with_random_velocity(vec);
                    i++;
                } while (i < count);
            }
        } else {
            particle->scatterList = NULL;
        }
    }
    return particle;
}
