typedef struct { char pad[0x28]; f32 cameraValue; } S;
typedef struct { char pad[8]; s32 firstFlagWord; char pad2[0xC]; s32 secondFlagWord; } T;
typedef struct { s32 firstWord; f32 copiedValue; } U;
void start_motion(void *, void *, s32, s32, s32, s32);
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 gInputPressed;
extern T gActorSlots;
extern U D_80045420;
extern f32 D_800458C4;
extern s32 gCameraMotion;
extern S gCamera;

/**
 * Decrements the float at gCamera+0x28 by the constant D_800458C4 and
 * copies the result to the float at D_80045420+4 (both globals are used
 * only by this function, so their wider meaning is not pinned down).
 * Then it requests slot-2 camera motion 0x58 (start frame 0xA, blend
 * parameter 0x28) if input bit 0x80 was just pressed, and again if both
 * actor-slot flag words at gActorSlots+0x18 and +8 are non-zero;
 * start_motion ignores a request for the already-current motion.
 */
void update_camera_value_and_start_motion(void) {
    gCamera.cameraValue -= D_800458C4;
    D_80045420.copiedValue = gCamera.cameraValue;
    if (gInputPressed.value & 0x80) {
        start_motion(&gCamera, &gCameraMotion, 0x58, 0xA, 0x28, 2);
    }
    if (gActorSlots.secondFlagWord != 0 && gActorSlots.firstFlagWord != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x58, 0xA, 0x28, 2);
    }
}
