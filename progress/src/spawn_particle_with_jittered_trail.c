typedef struct { f32 x, y, z; } V3;
typedef struct { s32 a, b; } Buf;
typedef struct { V3 pos; V3 vel; u8 pad18[0x2C]; Buf *unk44; s32 unk48; f32 unk4C; f32 unk50; f32 unk54; } Obj;
s32 alloc_zeroed_block(s32, s32, s32);
f32 random_offset(f32);
Obj *spawn_particle(V3 *, V3 *, s32 *);
void *spawn_jittered_particle(void *, f32 *);
extern s32 D_80036CC8;

/**
 * Spawns a particle at spawnPos (effect definition D_80036CC8) with no
 * second spawn argument, and if one is created sets its field at +0x4C
 * from the ROM constant at 0x2159DC, copies initialVel into its velocity,
 * and attaches a zeroed 0x84-byte trail block. It then spawns 32 jittered
 * particles around the particle position: each gets a random velocity
 * within velocityJitter (ROM 0x2159E0) and a position offset within
 * positionJitter (ROM 0x2159E4), via spawn_jittered_particle. The fields
 * at +0x50/+0x54 are set to the ROM constant at 0x2159E8.
 */
void spawn_particle_with_jittered_trail(V3 *spawnPos, V3 *initialVel) {
    Obj *particle;
    Buf *trailBuf;
    V3 jitterPos;
    V3 randomVel;
    u32 count;
    f32 velocityJitter;
    f32 positionJitter;
    f32 trailParam;

    particle = spawn_particle(spawnPos, NULL, &D_80036CC8);
    if (particle != NULL) {
        particle->unk4C = *(f32 *)0x2159DC;
        trailBuf = (Buf *)alloc_zeroed_block(0x84, 2, 0);
        particle->unk44 = trailBuf;
        if (trailBuf != NULL) {
            count = 0;
            velocityJitter = *(f32 *)0x2159E0;
            positionJitter = *(f32 *)0x2159E4;
            trailParam = *(f32 *)0x2159E8;
            particle->vel = *initialVel;
            particle->unk50 = trailParam;
            particle->unk54 = trailParam;
            trailBuf->a = 0;
            trailBuf->b = 0;
            do {
                randomVel.x = random_offset(velocityJitter);
                randomVel.y = random_offset(velocityJitter);
                randomVel.z = random_offset(velocityJitter);
                jitterPos = particle->pos;
                jitterPos.x += random_offset(positionJitter);
                jitterPos.y += random_offset(positionJitter);
                count++;
                jitterPos.z += random_offset(positionJitter);
                spawn_jittered_particle(&jitterPos, &randomVel.x);
            } while (count < 0x20);
        }
    }
}
