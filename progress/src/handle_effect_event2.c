typedef struct { f32 x, y, z, w; } EffectEvent2Entry;
typedef struct { u8 pad0[0x1C]; EffectEvent2Entry *entries; } EffectEvent2Table;
typedef struct { u8 pad0[8]; u16 index; } EffectEvent2Index;
typedef struct { EffectEvent2Table *table; EffectEvent2Index *index; } EffectEvent2Info;
typedef struct {
    u8 pad0[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1C];
    u8 flags;
    u8 state;
    u8 pad52[0x1A];
    EffectVec direction;
    u8 pad78[0xC];
    EffectVec rotation;
} EffectEvent2Object;
extern EffectVec gParticleVelBase;
void play_effect_sound(void *, s32);
void play_sound_by_index(void *, s32);
void run_contact_callback(void *, void *);

/**
 * Handles an effect object's events (called through a dispatch table);
 * twin of handle_effect_event. Event 3 resets both life values to a
 * pool constant, copies the base velocity into rotation, and plays
 * sound 0x2D at the object. Event 2 runs the contact callback, resets
 * the life values, plays the same sound, and copies the base velocity
 * into rotation. Event 0 derives rotation from the indexed table
 * entry (a two-argument sqrtf whose second argument is ignored by the
 * game's sqrtf), sets flags bit 2, copies the base velocity into
 * direction, plays the effect sound, and resets the life values.
 * Every event advances the object's state by one. The 0x216A94/98/9C
 * addresses are float constants in an unsplit segment.
 */
void handle_effect_event2(EffectEvent2Object *object, s32 event, EffectEvent2Info *info) {
    if (event == 3) {
        u8 prevState = object->state;
        f32 lifeValue = *(f32 *)0x216A94;
        object->state = prevState + 1;
        object->lifeRemaining = object->lifeTotal = lifeValue;
        object->rotation = gParticleVelBase;
        play_sound_by_index(object, 0x2D);
    } else if (event == 2) {
        run_contact_callback(object, info);
        {
            f32 lifeValue = *(f32 *)0x216A98;
            u8 prevState = object->state;
            object->state = prevState + 1;
            object->lifeRemaining = object->lifeTotal = lifeValue;
        }
        play_sound_by_index(object, 0x2D);
        object->rotation = gParticleVelBase;
    } else if (event == 0) {
        EffectEvent2Entry *entry = &info->table->entries[info->index->index];
        object->rotation.x = ((f32 (*)(f32, f32))sqrtf)(__builtin_sqrtf(entry->x * entry->x + entry->z * entry->z), -entry->y);
        object->rotation.y = ((f32 (*)(f32, f32))sqrtf)(-entry->x, -entry->z);
        object->rotation.z = 0.0f;
        object->flags |= 4;
        object->direction = gParticleVelBase;
        play_effect_sound(object, 2);
        {
            u8 prevState = object->state;
            f32 lifeValue = *(f32 *)0x216A9C;
            object->state = prevState + 1;
            object->lifeRemaining = object->lifeTotal = lifeValue;
        }
        play_sound_by_index(object, 0x2D);
    }
}
