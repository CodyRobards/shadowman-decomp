typedef struct { f32 x; f32 y; f32 z; } V3f;
/* Camera motion controller at gCameraMotion (0x80075518). The fields named here live on
 * camera track 2 (start_motion's track argument 2), whose slots start 4 bytes into it. */
typedef struct { char pad0[0xA]; s16 duration; char padC[0x16]; s16 prevMotionId; char pad24[0xA]; s16 motionCounter; } CameraMotionState;
/* One collision contact; the float at +8 is added to the shake focus height. */
typedef struct { char pad0[8]; f32 yOffset; char padC[0x4C]; } ContactEntry;
/* A camera focus target: object header, then its world position at +0x24. */
typedef struct { char pad0[0x24]; V3f pos; char pad30[0x10]; } CameraTarget;
/* The camera itself: same header-plus-position layout as a focus target. */
typedef struct { char pad0[0x24]; V3f pos; } CameraObject;
extern s32 gCameraSlotCounter;
extern s32 gCameraEventFlags;
extern ContactEntry gContacts[];
extern f32 gTransitionRadiusSq;
extern s32 D_800458F0;
extern s32 gAltViewActive;
extern s32 gCameraModeIndex;
extern u8 *D_80075510;
extern CameraMotionState gCameraMotion;
extern s16 gCameraMotionId;
extern u16 gCameraMotionMode;
extern CameraTarget *gCameraTargets;
extern CameraObject gCamera;
extern u8 gCameraPos[];
extern s32 gUnderwater;
extern u8 D_8007DB7F;
extern u8 gFreezeUpdates;
void start_motion(void *, void *, s32, s32, s32, s32);
void start_random_underwater_motion(void);
void play_camera_impact(void *, s32, s32);
void apply_camera_impulse(u32);
int get_state_value(int);
s32 sound_effect_suppression_active(void);
u32 random_next(void);
void play_sound(s32, void *, s32);

/**
 * Shake the camera when something hits, explodes or otherwise jolts it.
 *
 * Once the camera is known to be free to react, the shake strength is reported as a camera
 * impulse and the camera motion is picked: play_camera_impact takes over when the motion
 * budget (get_state_value(1)) is spent, an underwater motion is restarted while submerged,
 * and otherwise the motion matching the running gCameraMotionId is restarted or a random one
 * is chosen. The shake focus then moves onto a camera target or a contact, and the matching
 * impact sound is played. Returns without doing anything while the camera is busy.
 */
void add_camera_shake(f32 strength, void *impactPos, s32 kind, s32 focusIndex) {
    f32 unused0[4];
    V3f focusPos;
    f32 unused1[4];
    CameraObject *cam = &gCamera;

    focusPos = cam->pos;
    if ((gAltViewActive != 0 || (gCameraSlotCounter < 3 && gCameraModeIndex == 0 && D_800458F0 == 0 && gCameraMotionId != 0x76 && !(gTransitionRadiusSq > 0.0f) && *(s16 *)(D_80075510 + 0x16) != 1 && gFreezeUpdates == 0))
        && (kind != 3 || !(gCameraEventFlags & 4)) && !(gCameraMotionMode & 4)) {
        if (D_8007DB7F == 0) {
            apply_camera_impulse((u32)({ u32 bits; if (!(*(f32 *)0x20DF64 <= strength)) bits = (s32)strength; else { bits = (s32)(strength - *(f32 *)0x20DF64); bits |= 0x80000000; } bits; }));
        }
        if (get_state_value(1) <= 0) {
            play_camera_impact(impactPos, kind, focusIndex);
            return;
        }
        if (gUnderwater != 0) {
            if (gCameraMotion.duration != 0 || gCameraMotion.motionCounter < 0x19) {
                if (gCameraMotion.prevMotionId == 0x2D) {
                    start_motion(&gCamera, &gCameraMotion, 0x2D, 0, 0x14, 2);
                } else if (gCameraMotion.prevMotionId == 0x2E) {
                    start_motion(&gCamera, &gCameraMotion, 0x2E, 0, 0x14, 2);
                } else if (gCameraMotion.prevMotionId == 0x2F) {
                    start_motion(&gCamera, &gCameraMotion, 0x2F, 0, 0x14, 2);
                } else {
                    start_random_underwater_motion();
                }
            } else {
                start_random_underwater_motion();
            }
            play_sound(0xC6, gCameraPos, 0);
        } else {
            switch (gCameraMotionId) {
            case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x3E: case 0x3F: case 0xA4: case 0xA5:
                start_motion(&gCamera, &gCameraMotion, 0xB4, 0, 0x14, 2);
                break;
            case 0x34: case 0x35: case 0x36: case 0x9F: case 0xA0: case 0xA1:
                start_motion(&gCamera, &gCameraMotion, 0xB3, 0, 0x14, 2);
                break;
            case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x4B: case 0x4C:
                start_motion(&gCamera, &gCameraMotion, 0xB7, 0, 0x14, 2);
                break;
            case 0x6F: case 0x70: case 0x71: case 0x72:
                break;
            default:
                switch ((s32)random_next() % 3) {
                case 0:
                    start_motion(&gCamera, &gCameraMotion, 0x6A, 0, 0, 2);
                    break;
                case 1:
                    start_motion(&gCamera, &gCameraMotion, 0x68, 0, 0, 2);
                    break;
                case 2:
                default:
                    start_motion(&gCamera, &gCameraMotion, 0x69, 0, 0, 2);
                    break;
                }
                break;
            }
            /* Focus indices 0..0x15 are camera targets; 0x16 and up are contacts. */
            if (focusIndex >= 0x16) {
                focusIndex -= 0x16;
                if (focusIndex < 0x10) {
                    focusPos.y += gContacts[focusIndex].yOffset;
                }
            } else if (focusIndex >= 0) {
                focusPos.x = gCameraTargets[focusIndex].pos.x;
                focusPos.y = gCameraTargets[focusIndex].pos.y;
                focusPos.z = gCameraTargets[focusIndex].pos.z;
            }
            if (sound_effect_suppression_active() == 0) {
                if (kind != 3) {
                    s32 soundThreshold = get_state_value(1) * 2;
                    if (get_state_value(0) < soundThreshold) {
                        play_sound(0xC6, gCameraPos, 0);
                    } else {
                        play_sound(0xCA, gCameraPos, 0);
                    }
                } else {
                    play_sound(0xBF, gCameraPos, 0);
                }
            }
        }
    }
}
