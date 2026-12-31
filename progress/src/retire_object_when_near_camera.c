s32 play_sound(s32, void *, s32);
f32 distance_sq_between_points(void *, void *);
s32 retire_actor(void *);
s32 count_menu_entries(s32);
s32 call_effect_channel_handler(s32, s32);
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
 * When the camera is not in mode bit 4 and the entry is not yet retired
 * (state != 0x10), retire it once its object comes within the threshold
 * squared distance at ROM 0x20B404 of the camera: play sound 0xD0 at the
 * camera position, retire the entry, and notify effect channel 7 with
 * 0x28 when at least two menu entries of type 2 exist, else 0x14.
 */
void retire_object_when_near_camera(RetireObjectEntry *entry) {
    u8 *object = entry->object;

    if (!(gCameraMotionMode & 4) && entry->state != 0x10 && distance_sq_between_points(gCameraPos, ((RetireObjectBody *)object)->position) < *(f32 *)0x20B404) {
        play_sound(0xD0, gCameraPos, 0);
        retire_actor(entry);
        call_effect_channel_handler(7, count_menu_entries(2) >= 2 ? 0x28 : 0x14);
    }
}
