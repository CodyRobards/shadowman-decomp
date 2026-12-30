typedef struct { f32 x, y, z, w; } EffectEventEntry;
typedef struct {
    u8 pad00[0x1C];
    s32 soundHandle;
    u8 pad20[0x0C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1C];
    u8 flags;
    u8 state;
    u8 pad52[2];
    u8 soundPosition[0x18];
    EffectVec direction;
    u8 pad78[0x0C];
    EffectVec rotation;
    EffectVec rotationStep;
} EffectEventObject;
typedef struct { u8 pad00[0x1C]; EffectEventEntry *entries; } EffectEventTable;
typedef struct { u8 pad00[8]; u16 index; } EffectEventIndex;
typedef struct { EffectEventTable *table; EffectEventIndex *index; } EffectEventInfo;
extern EffectVec gParticleVelBase;
extern s16 D_00216C40;
s32 play_sound_at(void *, s32, s16);
void play_effect_sound(void *, s32);
void play_sound_by_index(void *, s32);
void run_contact_callback(void *, void *);

/* Handles an effect object's events (called through a dispatch table):
 * event 3 sets both life values to a per-event constant, copies the base
 * velocity into rotation, and plays sound 0x3F once (flags bit 2);
 * event 2 runs the contact callback, resets the life values and plays the
 * effect sound; event 0 derives rotation from the indexed table entry,
 * plays the effect sound and starts a positioned sound at soundPosition.
 * Every event bumps state and, at the end, rotationStep follows direction.
 * The 0x216B44/48/4C addresses are float constants in an unsplit segment. */
void handle_effect_event(EffectEventObject *object, s32 event, EffectEventInfo *info) {
    if (event == 3) {
        u8 prevState = object->state;
        f32 lifeValue = *(f32 *)0x216B44;
        object->state = prevState + 1;
        object->lifeRemaining = object->lifeTotal = lifeValue;
        object->rotation = gParticleVelBase;
        if (!(object->flags & 4)) {
            play_sound_by_index(object, 0x3F);
            object->flags |= 4;
        }
    } else if (event == 2) {
        run_contact_callback(object, info);
        {
            f32 lifeValue = *(f32 *)0x216B48;
            u8 prevState = object->state;
            object->state = prevState + 1;
            object->lifeRemaining = object->lifeTotal = lifeValue;
        }
        play_effect_sound(object, 2);
        object->rotation = gParticleVelBase;
    } else if (event == 0) {
        EffectEventEntry *entry = &info->table->entries[info->index->index];
        object->rotation.x = ((f32 (*)(f32, f32))sqrtf)(__builtin_sqrtf(entry->x * entry->x + entry->z * entry->z), -entry->y);
        object->rotation.y = ((f32 (*)(f32, f32))sqrtf)(-entry->x, -entry->z);
        object->rotation.z = 0.0f;
        object->flags |= 4;
        object->direction = gParticleVelBase;
        play_effect_sound(object, 2);
        {
            u8 prevState = object->state;
            f32 lifeValue = *(f32 *)0x216B4C;
            s32 soundId = D_00216C40;
            object->state = prevState + 1;
            object->lifeRemaining = object->lifeTotal = lifeValue;
            object->soundHandle = play_sound_at(object->soundPosition, 0x7F, soundId);
        }
    }
    object->rotationStep = object->direction;
}
