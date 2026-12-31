#define V (*(f32 *)(D_8007BDA8 + 4))
s32 play_sound();
s32 start_motion();
s32 apply_camera_impulse();
s32 get_state_value();
extern char gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
extern char gCameraPos[];
extern char D_8007BDA8[];

/**
 * Chooses camera motions and sounds from the vertical velocity (the .y at D_8007BDA8+4): in level kind
 * 0 below the first threshold it applies a camera impulse scaled by that velocity and starts motion
 * 0x4D/0x4E by state value; otherwise it plays threshold sounds and starts motion 0x1E/0x13 depending
 * on whether an input is held.
 */
void update_camera_velocity_motion(void) {
    char *levels;
    s32 soundId;
    s32 motionId;
    f32 *velocityYPtr;
    f32 velocityY;

    if (V < *(f32 *)0x2186CC) {
        velocityYPtr = D_8007BDA8 + 4;
        levels = gLevels;
        if ((*(s16 *)((s8 *)((gLevelId * 0x34) + levels) + 8)) == 0) {
            apply_camera_impulse((s32) (fabsf(V + *(f32 *)0x2186D0) * *(f32 *)0x2186D4));
            play_sound(0x112, gCameraPos, 0);
            play_sound(-1, gCameraPos, 0);
            if (get_state_value(1) <= 0) {
                motionId = 0x4E;
                start_motion(gCameraPos - 0x24, gCameraMotion, motionId, 0xA, 0, 2);
            } else {
                motionId = 0x4D;
                start_motion(gCameraPos - 0x24, gCameraMotion, motionId, 0xA, 0, 2);
            }
            return;
        }
    }
    velocityYPtr = D_8007BDA8 + 4;
    velocityY = *velocityYPtr;
    soundId = -1;
    if ((velocityY < *(f32 *)0x2186D8) || (soundId = 0xC5, (velocityY < *(f32 *)0x2186DC))) {
        play_sound(soundId, gCameraPos, 0);
    }
    if (gInputHeld & 1) {
        start_motion(gCamera, gCameraMotion, 0x1E, 0xA, 0, 2);
    } else {
        start_motion(gCamera, gCameraMotion, 0x13, 0xA, 0, 2);
    }
    if (V < *(f32 *)0x2186E0) {
        play_sound(0x112, gCameraPos, 0);
    }
}
