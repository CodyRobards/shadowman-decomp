extern s32 play_sound(s32, void *, s32);
extern f32 distance_sq_between_points(void *, void *);
extern void retire_actor(void *);
extern void call_effect_channel_handler(s32, s32);
extern u16 gCameraMotionMode;
extern char gCameraPos[];

/* Linked object whose position (+0x24, via the pointer at +8) is tested
 * against the camera; state at +0x16 is 0x10 once retired. */
typedef struct {
    u8 pad00[8];
    u8 *object;
    u8 pad0C[0xA];
    s16 state;
} RetireObjectEntry;

typedef struct {
    u8 pad00[0x24];
    f32 position[3];
} RetireObjectBody;

/**
 * When the entry is not yet retired (state != 0x10), the camera is not in
 * mode bit 4, and the entry's object comes within the threshold squared
 * distance at ROM 0x20B400 of the camera, this plays sound 0xE4 at the
 * camera position, retires the entry, and notifies effect channel 1
 * with 500.
 */
void retire_object_when_near_camera_e4(RetireObjectEntry *entry) {
    u8 *object = entry->object;

    if (entry->state != 0x10 && !(gCameraMotionMode & 4) && distance_sq_between_points(gCameraPos, ((RetireObjectBody *)object)->position) < *(f32 *)0x20B400) {
        play_sound(0xE4, gCameraPos, 0);
        retire_actor(entry);
        call_effect_channel_handler(1, 0x1F4);
    }
}
