/* One entry of the entity pool (gEntityPool, 0x5C bytes per slot): the
   s16 at +0 is the entry kind (6 = attached light, see
   update_rising_object_lights), +0x2C is the owning actor pointer and
   the word at +0x34 is cleared together with the kind when an entry is
   freed below. */
typedef struct {
    s16 kind;
    s16 field02;
    u8 pad04[0x28];
    void *owner;
    u8 pad30[4];
    s32 field34;
    u8 pad38[0x24];
} EntityPoolEntry;

/* One node of the active-particle list (gActiveParticles): next at
   +0x3C, the word cleared on reset at +0x64, and the flag byte at
   +0x72 (bit 2 gates that clear). */
typedef struct ActiveParticle ActiveParticle;
struct ActiveParticle {
    u8 pad00[0x3C];
    ActiveParticle *next;
    u8 pad40[0x24];
    s32 field64;
    u8 pad68[0x0A];
    u8 flags;
};

/* One node of the active spawn-node list (gActiveSpawnNodes, see
   spawn_effect_at's SpawnNode): next at +0, the word at +0x18 cleared
   on reset, and the flag byte at +0x50 (bit 0 gates that clear). */
typedef struct ActiveSpawnNode ActiveSpawnNode;
struct ActiveSpawnNode {
    ActiveSpawnNode *next;
    u8 pad04[0x14];
    s32 field18;
    u8 pad1C[0x34];
    u8 flags;
};

extern u32 gEntityPoolCount;
extern EntityPoolEntry *gEntityPool;
extern ActiveParticle *gActiveParticles;
extern ActiveSpawnNode *gActiveSpawnNodes;

/* Clears transient level state when a level is activated: frees every
   entity-pool entry of kind 6 or above (the attached lights) by
   marking it kind -1 and clearing its second short, owner and +0x34
   word, then walks the active particle and spawn-node lists clearing
   the flagged word on each flagged node (particle +0x64 when flag bit
   2 is set, spawn node +0x18 when flag bit 0 is set). Called from the
   level-activation and camera setup paths so the previous level's
   lights and effects do not carry over. */
void reset_active_entities(void) {
    u32 i;
    ActiveParticle *particle;
    ActiveSpawnNode *spawnNode;
    for (i = 0; i < gEntityPoolCount; i++) {
        EntityPoolEntry *entry = &gEntityPool[i];
        if (entry->kind >= 6) {
            entry->kind = -1;
            entry->field34 = 0;
            entry->field02 = 0;
            entry->owner = 0;
        }
    }
    particle = gActiveParticles;
    while (particle != NULL) {
        ActiveParticle *nextParticle = particle->next;
        if (particle->flags & 4) {
            particle->field64 = 0;
        }
        particle = nextParticle;
    }
    spawnNode = gActiveSpawnNodes;
    while (spawnNode != NULL) {
        ActiveSpawnNode *nextSpawnNode = spawnNode->next;
        if (spawnNode->flags & 1) {
            spawnNode->field18 = 0;
        }
        spawnNode = nextSpawnNode;
    }
}
