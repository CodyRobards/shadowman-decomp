extern void *gBody;
extern void play_sound(s16, void *, s32, s32);

typedef struct { u8 pad[0x14]; s16 idx; } S80246834_A;
typedef struct { u8 pad[4]; void *arr; } S80246834_B;

/**
 * Fires the animation frame events for the entity's current frame index: looks up the
 * frame-event table (entity+0x10 -> +0x28) and, if the index is within the event count
 * and the current value (a float field of the body as int when anim flag bit 4 is set,
 * otherwise the entity's first word) has reached the event's threshold frame, plays the
 * event's sound (id at +2, -1 for none) at the body position and calls its callback
 * (at +4), then advances the frame counter at entity+0x14. gBody is set to the body for
 * the duration so the sound/callback find it there.
 */
void update_anim_frame_events(void *entity, void *body) {
    char *eventTable = *(char **)(*(char **)((char *)entity + 0x10) + 0x28);
    s16 frameIndex;
    s32 currentValue;
    char *event;
    if (eventTable != 0) {
        gBody = body;
        frameIndex = ((S80246834_A *)entity)->idx;
        event = (char *)((S80246834_B *)eventTable)->arr + frameIndex * 12;
        if (**(u32 **)((char *)entity + 0x10) & 4) {
            currentValue = (s32)*(f32 *)(*(char **)((char *)body + 0x6C) + 0xC);
        } else {
            currentValue = *(s32 *)entity;
        }
        if (frameIndex < *(s16 *)eventTable) {
            if (currentValue >= *(s16 *)event) {
                if (*(s16 *)(event + 2) != -1) {
                    play_sound(*(s16 *)(event + 2), (char *)body + 0x24, 0, currentValue);
                }
                if (*(void **)(event + 4) != 0) {
                    ((void (*)(void))*(void **)(event + 4))();
                }
                *(s16 *)((char *)entity + 0x14) += 1;
            }
        }
    }
}
