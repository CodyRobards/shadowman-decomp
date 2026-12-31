typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec8029FD28;

typedef struct {
    Vec8029FD28 pos;
    Vec8029FD28 prev;
    u8 pad_18[0x38];
    f32 scale50;
    f32 scale54;
    s32 state58;
    u8 pad_5C[0x10];
    s32 count6C;
    u8 pad_70[2];
    s8 kind72;
} Obj8029FD28;

typedef struct {
    u8 pad_000[0x1A2];
    u16 evictedModelCacheIndex;
} State8029FD28;

void evict_model_cache_entry(u16);
Obj8029FD28 *spawn_particle(void *, s32, void *);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern State8029FD28 gAcquiredObjectTable;
extern u8 gParticleVelBase[];
extern u8 gCenterFlashParticleType[];

/**
 * Spawns a flash particle at the centre of the screen. It first evicts the
 * model-cache entry recorded in the effect state and replaces it with index
 * 0x3F, then places the new particle at (screenWidth/2, screenHeight/2,
 * constant z), copies that position into its previous position, and sets its
 * two scale fields to a constant, its state to 0, its count to 0x22 and its
 * kind byte to 8. Returns the particle, or NULL if none was available.
 */
Obj8029FD28 *spawn_center_flash_particle(void)
{
    Obj8029FD28 *obj;

    obj = spawn_particle(gParticleVelBase, 0, gCenterFlashParticleType);
    evict_model_cache_entry(gAcquiredObjectTable.evictedModelCacheIndex);
    gAcquiredObjectTable.evictedModelCacheIndex = 0x3F;
    if (obj != NULL) {
        obj->pos.x = gScreenWidth >> 1;
        obj->pos.y = gScreenHeight >> 1;
        obj->pos.z = *(f32 *)0x215E34;
        obj->prev = obj->pos;
        {
            f32 scale = *(f32 *)0x215E38;
            obj->count6C = 0x22;
            obj->kind72 = 8;
            obj->state58 = 0;
            obj->scale50 = scale;
            obj->scale54 = scale;
        }
    }
    return obj;
}
