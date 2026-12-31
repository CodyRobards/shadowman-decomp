/* A 3-float vector: particle velocities and rotation angles (degrees). */
typedef struct {
    f32 x, y, z;
} BurstVec3;

s32 random_next(void);
void angles_to_matrix(BurstVec3 *, f32 (*)[3]);
void spawn_burst_particle(void *, BurstVec3 *, f32, s32);
extern BurstVec3 gRandomBurstBaseVector;

/* Rotate a vector by a 3x3 matrix (stored in the first three rows). */
static inline void rotate_vector(BurstVec3 *source, f32 matrix[][3], BurstVec3 *result) {
    result->x = source->x * matrix[0][0] + source->y * matrix[0][1] + source->z * matrix[0][2];
    result->y = source->x * matrix[1][0] + source->y * matrix[1][1] + source->z * matrix[1][2];
    result->z = source->x * matrix[2][0] + source->y * matrix[2][1] + source->z * matrix[2][2];
}

/**
 * Spawn a burst of 20 particles from an effect. For each particle, the
 * fixed direction gRandomBurstBaseVector is rotated by fresh random angles
 * (0-359 degrees per axis) and scaled by the burst-speed float at
 * 0x2163CC, giving a random-direction velocity; spawn_burst_particle then
 * creates the particle at the effect's position (+0x54) with scale 0.95
 * and type 2. Called by the effect contact handler when the effect hits.
 */
void spawn_random_burst_particles(void *effect) {
    BurstVec3 burstVelocity;
    BurstVec3 randomAngles;
    f32 m[4][3];
    u32 particleIndex;

    f32 burstSpeed = *(f32 *)0x2163CC;

    for (particleIndex = 0; particleIndex < 20; particleIndex++) {
        randomAngles.x = random_next() % 360;
        randomAngles.y = random_next() % 360;
        randomAngles.z = random_next() % 360;
        angles_to_matrix(&randomAngles, m);
        rotate_vector(&gRandomBurstBaseVector, m, &burstVelocity);
        burstVelocity.x *= burstSpeed;
        burstVelocity.y *= burstSpeed;
        burstVelocity.z *= burstSpeed;
        spawn_burst_particle((void *)((u8 *)effect + 0x54), &burstVelocity, 0.95f, 2);
    }
}
