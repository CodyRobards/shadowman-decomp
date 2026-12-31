extern s32 play_sound(s32, void *, s32);
extern f32 distance_sq_between_points(void *, void *);
extern void retire_actor(void *);
extern void call_effect_channel_handler(s32, s32);
extern u16 gCameraMotionMode;
extern char gCameraPos[];
/**
 * Retire an object entry when the camera gets close: if camera motion mode
 * bit 2 (value 4) is clear, the entry is not already retired (state 0x10),
 * and the squared distance from the camera to the entry's object position
 * is under the ROM-stored threshold at 0x20B408, play sound 0xD0 at the
 * camera, retire the entry, and notify effect channel 9 with argument 0x28.
 * The object pointer is loaded before the guards, as in the original.
 */
typedef struct RetireObjectEntry {
    u8 pad00[8];
    struct RetireObjectBody *object;
    u8 pad0C[0xA];
    s16 state;
} RetireObjectEntry;
typedef struct RetireObjectBody {
    u8 pad00[0x24];
    f32 position[3];
} RetireObjectBody;

void retire_object_when_near_camera_d0(RetireObjectEntry *arg0) {
    RetireObjectBody *object = arg0->object;
    if (!(gCameraMotionMode & 4) && arg0->state != 0x10 && distance_sq_between_points(gCameraPos, object->position) < *(f32 *)0x20B408) {
        play_sound(0xD0, gCameraPos, 0);
        retire_actor(arg0);
        call_effect_channel_handler(9, 0x28);
    }
}
