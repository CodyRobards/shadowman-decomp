extern s32 play_sound(s32, void *, s32);
extern f32 distance_sq_between_points(void *, void *);
extern void retire_actor(void *);
extern s32 call_effect_channel_handler(s32, s32);
extern char gCameraPos[];

/* Linked object whose position (+0x24, via the pointer at +8) is tested
 * against the camera; state at +0x16 is 0x10 once retired. */
typedef struct {
    u8 pad00[8];
    void *object;
    u8 pad0C[0xA];
    s16 state;
} RetireObjectEntry;

typedef struct {
    u8 pad00[0x24];
    f32 position[3];
} RetireObjectBody;

/**
 * Retire an object entry when the camera gets close and effect channel 6
 * reports ready: if the entry is not already retired (state != 0x10), the
 * squared distance from the camera to the entry's object position is under
 * the threshold stored at ROM 0x20B40C, and calling effect channel 6 with
 * argument 0xC returns nonzero, plays sound 0xD0 at the camera position and
 * retires the entry.
 */
void retire_object_near_camera_d0_channel6(RetireObjectEntry *entry) {
    void *object = entry->object;

    if (entry->state != 0x10 && distance_sq_between_points(gCameraPos, ((RetireObjectBody *)object)->position) < *(f32 *)0x20B40C && call_effect_channel_handler(6, 0xC) != 0) {
        play_sound(0xD0, gCameraPos, 0);
        retire_actor(entry);
    }
}
