#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 random_next();
s32 set_mem();
f32 random_offset(f32);
f32 random_scaled(f32);
s32 transform_motion_point();
s32 spawn_effect(s32, f32 *, f32 *, f32, f32, s32);
s32 spawn_scatter_particle(f32 *, f32 *, f32, f32, s32);
extern u8 D_217D88[];
typedef struct { f32 x, y, z; } F32x3;

/**
 * Spawns one frame's worth of particles for an effect record.
 *
 * When the actor has a model, every one of its motion points is transformed to
 * world space; on the second and later frames the spawn point is pulled back
 * along the movement since last frame (stored in the record's point buffer) to
 * give the particle velocity, and a scatter particle or effect 0x2C is spawned
 * there, with a rare 0x2B. Without a model it emits ten scatter particles
 * around the effect's fallback position instead. The jittered copies written to
 * `jittered` are computed but never used.
 */
void spawn_effect_particles(void *effect, void *actor, void *args) {
    u8 *base_D_217D88 = D_217D88;
    char localPos[0x10];
    f32 point[3];
    f32 vel[3];
    f32 jittered[3];
    f32 effSize;
    f32 sizeB;
    f32 scatterSize;
    f32 dragK;
    f32 scatterAmt;
    f32 jitterAmt;
    f32 sizeBase;
    f32 vy;
    f32 vz;
    f32 vx;
    s32 roll;
    u32 i;
    void *model;
    void *stateBuf;
    void *prevPts;

    set_mem(localPos, 0, 0xC);
    *(F32x3 *)&vel[0] = *(F32x3 *)base_D_217D88;
    stateBuf = (*(s32 **)((s8 *)effect + 0x20));
    model = (*(s32 **)((s8 *)actor + 0x10C));
    prevPts = NULL;
    if (stateBuf != NULL) {
        prevPts = stateBuf;
    }
    i = 0;
    if (model != NULL) {
        if ((*(s16 *)((s8 *)model + 0x3E)) != 0) {
            jitterAmt = *(f32 *)0x217D94;
            dragK = *(f32 *)0x217D98;
            sizeBase = *(f32 *)0x217D9C;
            do {
                do { transform_motion_point(model, i, localPos, point); } while (0);
                jittered[0] = point[0] + random_offset(jitterAmt);
                jittered[1] = point[1] + random_offset(jitterAmt);
                jittered[2] = point[2] + random_offset(jitterAmt);
                if (((*(u8 *)((s8 *)effect + 0x16)) == 1) && ((*(s32 **)((s8 *)effect + 0x20)) != NULL)) {
                    vx = (point[0] - (*(f32 *)((s8 *)((char *) (prevPts) + i * 0xC) + 0))) * dragK;
                    vel[0] = vx;
                    vy = (point[1] - (*(f32 *)((s8 *)((char *) (prevPts) + i * 0xC) + 4))) * dragK;
                    vel[1] = vy;
                    vz = (point[2] - (*(f32 *)((s8 *)((char *) (prevPts) + i * 0xC) + 8))) * dragK;
                    point[0] -= vx;
                    point[1] -= vy;
                    vel[2] = vz;
                    point[2] -= vz;
                    vel[1] += random_scaled(*(f32 *)0x217DA0) + *(f32 *)0x217DA4;
                } else {
                    vel[1] = random_scaled(*(f32 *)0x217DA8) + *(f32 *)0x217DAC;
                }
                if ((random_next() % 10) >= 5) {
                    spawn_scatter_particle(point, vel, 0.9f, 15.0f, 2);
                } else {
                    effSize = random_scaled(*(f32 *)0x217DB0) + sizeBase;
                    spawn_effect(0x2C, point, vel, effSize, random_scaled(*(f32 *)0x217DB4) + sizeBase, 1);
                }
                if (prevPts != NULL) {
                    *(F32x3 *)((char *)(((char *) (prevPts) + i * 0xC)) + 0x0) = *(F32x3 *)&point[0];
                }
                roll = random_next();
                if ((roll % 10) >= 9) {
                    sizeB = random_scaled(*(f32 *)0x217DB8) + *(f32 *)0x217DBC;
                    spawn_effect(0x2B, point, vel, sizeB, random_scaled(*(f32 *)0x217DC0) + *(f32 *)0x217DC4, 1);
                }
                i += 1;
            } while (i < (u32) (*(s16 *)((s8 *)model + 0x3E)));
        }
    } else {
        f32 fzero;
        do { scatterAmt = *(f32 *)0x217DC8; } while (0);
        fzero = 0.0f;
        point[2] = fzero;
        point[1] = fzero;
        point[0] = fzero;
        do {
            jittered[0] = (*(f32 *)((s8 *)args + 0x24)) + random_offset(scatterAmt);
            jittered[1] = (*(f32 *)((s8 *)args + 0x28));
            i += 1;
            jittered[2] = (*(f32 *)((s8 *)args + 0x2C)) + random_offset(scatterAmt);
            scatterSize = random_scaled(*(f32 *)0x217DCC) + scatterAmt;
            spawn_scatter_particle(point, vel, 0.98f, scatterSize, (random_next() % 2) + 1);
        } while (i < 0xAU);
    }
}
