/* Light-pool entry (0x5C bytes in gEntityPool): `type` selects a handler in
 * emit_entity_pool_lights's switch (type 6 = steady point light, drawn by
 * accumulate_visible_pool_light/accumulate_light_shades when `frameStamp` is the current
 * frame). `rangeSq` is the squared falloff range accumulate_light_shades
 * compares against squared distances. `brightness` (+0x18) is the level the
 * flickering light types animate between their min/max fields. */
typedef struct Light {
    s16 type;
    s16 pad02;
    f32 x, y, z;
    f32 radius;
    f32 rangeSq;
    f32 brightness;
    u8 r, g, b, pad1F;
    f32 lastX, lastY, lastZ;
    s32 pad2C;
    s32 frameStamp;
    u8 pad34[0x28];
} Light;
/* Spawn node (see spawn_effect_at's SpawnNode) carrying a light emitter:
 * the init hook fills in `glow`, `radius` at +0x38 and the colour at +0x48;
 * flag bit 0 (set by the spawn definition) means "emit a light this frame". */
typedef struct SpawnLightNode {
    struct SpawnLightNode *next;
    u8 pad04[0x14];
    Light *glow;
    u8 pad1C[0x1C];
    f32 radius;
    u8 pad3C[0xC];
    u8 r, g, b, pad4B[5];
    u8 flags;
    u8 pad51[3];
    f32 x, y, z;
} SpawnLightNode;
/* Active effect particle (see spawn_particle): a particle with flag bit 2
 * carries a light whose position, radius (+0x60) and colour are copied from
 * the particle each frame. */
typedef struct ActiveParticle {
    f32 x, y, z;
    u8 pad0C[0x30];
    struct ActiveParticle *next;
    u8 pad40[0x20];
    f32 radius;
    Light *glow;
    u8 r, g, b, pad6B[7];
    u8 flags;
} ActiveParticle;
s32 find_free_entity_slot(void);
extern s32 gFrameCount;
extern Light *gEntityPool;
extern ActiveParticle *gActiveParticles;
extern SpawnLightNode *gActiveSpawnNodes;

/**
 * Refreshes the point lights attached to light emitters for this frame.
 * Walks the active spawn nodes (flag bit 0) and effect particles (flag
 * bit 2); each flagged emitter gets a type-6 light-pool entry (allocated
 * from the pool on first use, abandoning the rest of the update if the
 * pool is full) stamped with the current frame and copied position,
 * radius and colour from the emitter, so accumulate_light_shades bakes
 * it into the level shading when the lights are drawn.
 */
void update_emitter_lights(void) {
    SpawnLightNode *node;
    SpawnLightNode *nextNode;
    ActiveParticle *particle;
    ActiveParticle *nextParticle;
    Light *light;
    s32 slot;


    gFrameCount++;
    node = gActiveSpawnNodes;
    if (node != NULL) {
        do {
            nextNode = node->next;
            if (node->flags & 1) {
                light = node->glow;
                if (light == NULL) {
                    slot = find_free_entity_slot();
                    if (slot == -1) {
                        return;
                    }
                    light = &gEntityPool[slot];
                    node->glow = light;
                    light->lastX = 1000000.0f;
                    light->lastY = 1000000.0f;
                    light->lastZ = 1000000.0f;
                }
                light->frameStamp = gFrameCount;
                light->type = 6;
                light->brightness = 1.0f;
                light->x = node->x;
                light->y = node->y;
                light->z = node->z;
                {
                    f32 radius = node->radius;
                    light->radius = radius;
                    light->rangeSq = radius * radius;
                }
                light->r = node->r;
                light->g = node->g;
                light->b = node->b;
            }
            node = nextNode;
        } while (node != NULL);
    }
    particle = gActiveParticles;
    if (particle != NULL) {
        do {
            nextParticle = particle->next;
            if (particle->flags & 4) {
                light = particle->glow;
                if (light == NULL) {
                    slot = find_free_entity_slot();
                    if (slot == -1) {
                        return;
                    }
                    light = &gEntityPool[slot];
                    particle->glow = light;
                    light->lastX = 1000000.0f;
                    light->lastY = 1000000.0f;
                    light->lastZ = 1000000.0f;
                }
                light->frameStamp = gFrameCount;
                light->type = 6;
                light->brightness = 1.0f;
                light->x = particle->x;
                light->y = particle->y;
                light->z = particle->z;
                {
                    f32 radius = particle->radius;
                    light->radius = radius;
                    light->rangeSq = radius * radius;
                }
                light->r = particle->r;
                light->g = particle->g;
                light->b = particle->b;
            }
            particle = nextParticle;
        } while (particle != NULL);
    }
}
