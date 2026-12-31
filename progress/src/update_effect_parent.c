typedef struct { u8 r, g, b, a; } EffectColor;

typedef struct {
    u32 count;
    void **items;
} EffectChildList;

/* Parent effect object (0x74 bytes): the anchor its child particles orbit
 * while it waits, and the sprite that fades once it wakes up.
 *   0x00 pos        world position
 *   0x0C intensity  magnitude handed to trigger_effect_activation_sound
 *   0x28 phase      advanced every frame, faster once active
 *   0x44 children   child particles ticked below
 *   0x4C size       sprite size, shrinks once active
 *   0x50 lifetime   seconds the effect runs for
 *   0x54 remaining  seconds left; drives the fade
 *   0x73 state      0 = waiting for the camera, 1 = active
 */
typedef struct {
    EffectVec pos;
    s32 intensity;
    u8 pad10[0x18];
    f32 phase;
    u8 pad2C[0x18];
    EffectChildList *children;
    u8 pad48[4];
    f32 size;
    f32 lifetime;
    f32 remaining;
    u8 pad58[0x1B];
    s8 state;
} EffectObject;

extern EffectClock gEffectState;
extern S_D_80075568_Layout gCamera;
extern EffectFrame *gLoadedObject;
s32 spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, EffectFrame *);
void trigger_effect_activation_sound(EffectObject *, s32);
EffectFrame *acquire_object(s32);
void update_effect_child_particle(void *, EffectObject *);

/**
 * Updates a parent effect for one frame. While it waits it advances its phase
 * and counts down; as soon as the camera is within 80 units it calls
 * trigger_effect_activation_sound (its sound plus camera motion), starts an 80-second life and
 * turns active, where it shrinks and fades instead. It then ticks every child
 * particle in its list and, while object 0x17's frames are loaded, draws its
 * own sprite quad scaled and faded by the life it has left.
 */
void update_effect_parent(EffectObject *effect)
{
    EffectVec toCamera;
    EffectColor colors[4];
    EffectChildList *childList;
    f32 drawSize;
    u8 alpha;
    u32 i;

    if (effect->state == 0) {
        effect->phase += gEffectState.delta * 2.5f;
        effect->remaining -= gEffectState.delta;
        if (effect->remaining <= 0.0f) {
            effect->remaining = 0.0f;
        }
        toCamera.x = effect->pos.x - gCamera.pos.x;
        toCamera.y = effect->pos.y - gCamera.pos.y;
        toCamera.z = effect->pos.z - gCamera.pos.z;
        if (toCamera.x * toCamera.x + toCamera.y * toCamera.y + toCamera.z * toCamera.z < 6400.0f) {
            trigger_effect_activation_sound(effect, effect->intensity);
            effect->remaining = effect->lifetime = 80.0f;
            effect->state++;
        }
    } else {
        effect->phase += gEffectState.delta * 8.5f;
        effect->size -= gEffectState.delta * 0.15f;
        if (effect->size < 0.0f) {
            effect->size = 0.0f;
        }
        effect->remaining -= gEffectState.delta;
        if (effect->remaining <= 0.0f) {
            effect->remaining = 0.0f;
        }
    }
    childList = effect->children;
    if (childList != NULL) {
        for (i = 0; i < childList->count; i++) {
            if (childList->items[i] != NULL) {
                update_effect_child_particle(childList->items[i], effect);
            }
        }
    }
    gLoadedObject = acquire_object(0x17);
    if (gLoadedObject != NULL) {
        if (effect->state == 0) {
            alpha = (u32) (effect->remaining / effect->lifetime * 255.0f);
            drawSize = effect->size * 60.0f;
        } else {
            alpha = (u32) (effect->remaining / effect->lifetime * 128.0f);
            drawSize = effect->remaining / effect->lifetime * 60.0f * effect->size;
        }
        for (i = 0; i < 4; i++) {
            if (effect->lifetime != 0.0f) {
                colors[i].r = colors[i].g = colors[i].b = (u32) (effect->remaining / effect->lifetime * 255.0f);
            } else {
                colors[i].r = colors[i].g = colors[i].b = 0xFF;
            }
            colors[i].a = alpha;
        }
        if (gLoadedObject != NULL) {
            spawn_sprite(effect->pos.x, effect->pos.y, effect->pos.z, drawSize, drawSize, 1.0f, colors[0].r, colors[0].g, colors[0].b, colors[0].a, gLoadedObject);
        }
    }
}
