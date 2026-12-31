s32 mem_block_alloc_zeroed(s32, s32, s32);
s32 lookup_texture_entry(s32, s16);
s32 get_anim_track(s32, s32);
s32 load_shape(s32, s16);
extern s32 gLoadedObject;

/* One model part of a ModelSource: a shape and its texture to resolve. */
typedef struct {
    s32 loadedShape;
    s32 objectId;
    s16 shapeIndex;
    s16 textureIndex;
    s32 texture;
} ModelPartRow;

/* One animation entry of a ModelSource: an anim track to resolve. */
typedef struct {
    s32 objectId;
    s32 animIndex;
    s32 pad8[2];
    s32 animTrack;
} AnimRow;

/* Source description an instance is created from. Flags: 2 = resolve
 * model parts, 4 = resolve animation tracks. */
typedef struct {
    s32 flags;
    s32 unk4;
    s32 partCount;
    s32 unkC;
    ModelPartRow *modelParts;
    s32 pad14[3];
    s32 animCount;
    AnimRow *animEntries;
} ModelSource;

/* Runtime model instance (0x18 bytes) created from a ModelSource. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    ModelSource *source;
    s16 unk14;
    s16 pad16;
} ModelInstance;

/**
 * Allocates a zeroed model instance for the given source. When the
 * source flags say so (2), every model part's shape is loaded and its
 * texture looked up (the last part's texture also goes to
 * gLoadedObject and the instance); when flag 4 is set, every anim
 * entry's track is resolved. Stored at +0x68 of the owning
 * actor/object by callers such as spawn_actor and spawn_object.
 */
ModelInstance *create_model_instance(ModelSource *modelSource)
{
    ModelInstance *instance;
    ModelPartRow *modelParts;
    AnimRow *animEntries;
    s32 i;

    instance = (ModelInstance *)mem_block_alloc_zeroed(0x18, 2, 0);
    if (modelSource->flags & 2) {
        instance->unkC = modelSource->unkC;
        modelParts = modelSource->modelParts;
        for (i = 0; i < modelSource->partCount; i++) {
            gLoadedObject = modelParts[i].texture = lookup_texture_entry(modelParts[i].objectId, modelParts[i].textureIndex);
            modelParts[i].loadedShape = load_shape(modelParts[i].objectId, modelParts[i].shapeIndex);
        }
        instance->unk0 = 0;
        instance->unk4 = 0;
        instance->unk14 = 0;
    }
    if (modelSource->flags & 4) {
        instance->unk8 = 0;
        instance->unk14 = 0;
        animEntries = modelSource->animEntries;
        if (animEntries != NULL) {
            for (i = 0; i < modelSource->animCount; i++) {
                animEntries[i].animTrack = get_anim_track(animEntries[i].objectId, animEntries[i].animIndex);
            }
        }
    }
    instance->source = modelSource;
    return instance;
}
