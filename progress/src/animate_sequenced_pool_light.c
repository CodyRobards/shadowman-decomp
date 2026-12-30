/* Light pool entry of kind 8 (see emit_entity_pool_lights): a timed sequence
 * of bytes (digits '0'..'9', zero-terminated) at +0x44 drives the light scale
 * at +0x18. frameStamp (+0x30) is the frame the entry was set up for; the
 * sequence index (+0x40), countdown (+0x42) and its reload value (+0x50) say
 * how often the scale steps to the next sequence byte. */
typedef struct {
    u8 pad00[0x18];
    f32 scale;
    u8 pad1C[0x14];
    s32 frameStamp;
    u8 pad34[0x0C];
    s16 sequenceIndex;
    u16 ticksUntilNextStep;
    u8 *sequence;
    u8 pad48[8];
    u16 stepTicks;
    u8 pad52[0x0A];
} SequencedPoolLight;

s32 is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
void deactivate_light_pool_entry(void *);
extern s32 gFrameCount;

/**
 * Advances a sequenced pool light (kind 8) by one frame, then bakes its
 * shades if its sphere is in view. A stale frame stamp deactivates the
 * entry instead. When the countdown at +0x42 reaches zero it reloads from
 * +0x50, advances the sequence index (wrapping to 0 on the zero terminator)
 * and sets the light scale to (sequence[index] - '0') times the constant at
 * 0x00202418; the entry is then accumulated when is_light_sphere_visible
 * says its bounding sphere intersects the frustum.
 */
void animate_sequenced_pool_light(SequencedPoolLight *light)
{
    u16 ticksLeft;
    s16 nextIndex;
    u8 *sequence;

    if (light->frameStamp != gFrameCount) {
        deactivate_light_pool_entry(light);
        return;
    }
    ticksLeft = light->ticksUntilNextStep - 1;
    light->ticksUntilNextStep = ticksLeft;
    if ((s32)((u32)ticksLeft << 16) <= 0) {
        nextIndex = light->sequenceIndex + 1;
        light->sequenceIndex = nextIndex;
        light->ticksUntilNextStep = light->stepTicks;
        sequence = light->sequence;
        if (sequence[nextIndex] == 0) {
            light->sequenceIndex = 0;
        }
        light->scale = (f32)((s32)light->sequence[light->sequenceIndex] - 0x30) * *(f32 *)0x00202418;
    }
    if (is_light_sphere_visible(light) != 0) {
        accumulate_light_shades(light);
    }
}
