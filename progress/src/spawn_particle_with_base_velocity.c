typedef struct { s32 a; s32 b; s32 c; } Triple;
typedef struct {
    u8 p0[0xC]; s32 unkC; u8 p10[0x14]; Triple unk24; u8 p30[0x1C]; f32 unk4C; f32 unk50; f32 unk54;
    s32 unk58; s32 unk5C; f32 unk60; u8 p64[4]; u8 unk68; u8 unk69; u8 unk6A; u8 p6B[7]; u8 unk72; u8 unk73;
} Obj;
extern Triple gParticleVelBase;
extern char D_80036C10[];
Obj *spawn_particle(s32, s32, char *);
void allocate_particle_pool(s32);
void add_object_to_entry_table(Obj *, s32);
void update_trail_random_offsets(Obj *, f32);

/**
 * Spawns and configures a particle: pops one from the free pool via spawn_particle (if the pool is
 * empty, allocate_particle_pool_blocks(1) grows it by one block and the spawn is retried once,
 * otherwise NULL is returned); stores scale at +0x4C, clears +0x58/+0x5C, registers the particle in
 * the entry table under entryKey, sets float fields +0x54/+0x50/+0x60 from ROM constants, clears
 * +0x73, copies gParticleVelBase into the velocity triple at +0x24, sets flag bytes +0x68=0xC8,
 * +0x69=0xA, +0x6A=0xFF, ORs 4 into +0x72, then refreshes the trail random offsets for the scale.
 */
Obj *spawn_particle_with_base_velocity(s32 templateId, f32 scale, s32 entryKey) {
    Obj *particle;

    particle = spawn_particle(templateId, 0, D_80036C10);
    if (particle == NULL) {
        allocate_particle_pool(1);
        particle = spawn_particle(templateId, 0, D_80036C10);
        if (particle == NULL) {
            return NULL;
        }
    }
    particle->unk4C = scale;
    particle->unk58 = 0;
    particle->unk5C = 0;
    add_object_to_entry_table(particle, entryKey);
    particle->unk58 = 0;
    particle->unk54 = *(f32 *)0x215D28;
    particle->unk50 = *(f32 *)0x215D2C;
    particle->unk73 = 0;
    particle->unk24 = gParticleVelBase;
    particle->unk60 = *(f32 *)0x215D30;
    particle->unk68 = 0xC8;
    particle->unk69 = 0xA;
    particle->unkC = 0;
    particle->unk6A = 0xFF;
    particle->unk72 |= 4;
    update_trail_random_offsets(particle, particle->unk4C);
    return particle;
}
