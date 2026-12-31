typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } CameraMotionEntryE094;
typedef struct { u8 pad0[4]; s16 currentIndex; u8 pad6[0x2A]; CameraMotionEntryE094 *entries; } CameraMotionListE094;
typedef struct { u8 pad0[0x1C]; void *typeTag; } ObjectTypeInfoE094;
typedef struct { s32 counter; } ObjectStateBlockE094;
typedef struct { u8 pad0[0x24]; f32 position[3]; u8 pad30[0x3C]; ObjectStateBlockE094 *stateBlock; } ShakeObjectE094;
typedef struct { u8 pad0[8]; ShakeObjectE094 *object; ObjectTypeInfoE094 *typeInfo; } ShakeEntryE094;
u32 random_next(void);
void add_camera_shake(f32, void *, s32, s32);
extern u8 D_24D44C[];
extern s32 gSwayClock;
extern s32 gLastCameraShakeClock;
extern CameraMotionListE094 gCameraMotion;
extern s32 D_8007BE5C;

/**
 * Rate-limited camera shake at an object's position (called while underwater):
 * skipped while the current camera motion has flag 0x40 in a nonzero mode other
 * than 5, or for counter 0/1 objects of the special type. Otherwise, when
 * gSwayClock has advanced more than 30 ticks (or moved backwards) since the last
 * shake, it records the clock and shakes the camera at the object with a random
 * strength of 0..700.
 */
void maybe_add_camera_shake_at_object(ShakeEntryE094 *entry) {
    ShakeObjectE094 *object = entry->object;
    s32 shakeStep = (s32)random_next() % 8;

    if ((gCameraMotion.entries[gCameraMotion.currentIndex].flags & 0x40) && D_8007BE5C != 0 && D_8007BE5C != 5) {
        return;
    }
    if (entry->typeInfo->typeTag == D_24D44C && object->stateBlock->counter < 2 && object->stateBlock->counter >= 0) {
        return;
    }
    if (gSwayClock > gLastCameraShakeClock + 30 || gSwayClock < gLastCameraShakeClock) {
        gLastCameraShakeClock = gSwayClock;
        add_camera_shake((f32)(shakeStep * 100), object->position, 0, -1);
    }
}
