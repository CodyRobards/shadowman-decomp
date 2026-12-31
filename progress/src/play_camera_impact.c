/* gCameraMotion viewed far enough in to reach the motion-mode word at +0x1C. */
typedef struct { u8 pad[0x1C]; u16 mode; } CameraMotionModeBits;
void play_sound(s32, void *, s32);
void send_channel_stop_message(void);
void receive_reply_is_zero(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void burst_actor(void *);
s32 pick_random_impact_motion();
void call_effect_channel_handler(s32, s32);
void init_effect_channel(s32, s32);
s32 flag_is_set(s32);
void start_ambient_effect(s32, const void *, s32, s32, s32);
void start_level_entry(s32);
extern s32 gCameraSnapFrames, gLevelId, gAltViewActive, gCameraModeIndex, gUnderwater;
extern u8 *D_80075510;
extern CameraMotionModeBits gCameraMotion;
extern s32 gCamera[], gCameraPos[], gSaveMenuState[];
typedef struct { s32 unk0; s32 kind; u8 pad8[0x48]; } KindRow;
typedef struct { u8 pad0[8]; KindRow *rows; } RowOwner;
typedef struct { u8 pad0[8]; RowOwner *owner; u8 padC[0x38]; s32 row; } Shooter;
extern Shooter *gCurEffectOwner;

/**
 * Plays the full response to a camera impact reported by add_camera_shake: it cancels the
 * alternate view, then - unless the camera motion mode forbids reacting - plays the impact
 * sound, starts the matching camera motion and queues the ambient screen effect for the
 * impact kind. Handles the underwater and level-flag 0x8A special cases; add_camera_shake
 * calls it once the camera's motion budget is spent.
 */
void play_camera_impact(void *impactPos, s32 kind, s32 focusIndex)
{
    CameraMotionModeBits *motion;

    receive_reply_is_zero(gSaveMenuState);
    send_channel_stop_message();
    if (gAltViewActive) {
        gAltViewActive = 0;
        gCameraModeIndex = 0;
        gCameraSnapFrames = 1;
    }
    motion = &gCameraMotion;
    if (motion->mode & 4) {
        return;
    }
    if (flag_is_set(0x8A)) {
        play_sound(0xC0, gCameraPos, 0);
        start_motion(gCameraPos - 9, motion, pick_random_impact_motion(), 0xA, 0x4B, 2);
        start_level_entry(0x10);
        return;
    }
    call_effect_channel_handler(4, -10000);
    init_effect_channel(0, 0);
    init_effect_channel(1, 0);
    if (gUnderwater) {
        play_sound(0xC3, gCameraPos, 0);
        start_motion(gCameraPos - 9, motion, 0x67, 0xA, 0x78, 2);
        if (kind == 3) {
            start_ambient_effect(3, impactPos, focusIndex, 0, 0x6E);
        } else {
            start_ambient_effect(0xA, impactPos, focusIndex, 0, gLevelId ? 0x32A : 0x6E);
        }
        return;
    }
    switch (kind) {
    case 8:
        start_ambient_effect(8, impactPos, focusIndex, 0, 0x6E);
        start_motion(gCamera, motion, 0xB0, 0xA, 0x4B, 2);
        burst_actor(D_80075510);
        return;
    case 9:
        play_sound(0xC2, gCameraPos, 0);
        start_ambient_effect(9, impactPos, focusIndex, 0, 0x6E);
        start_motion(gCameraPos - 9, motion, 0xB2, 0xA, 0x4B, 2);
        return;
    case 3:
        play_sound(0xC1, gCameraPos, 0);
        start_ambient_effect(3, impactPos, focusIndex, 0, 0x6E);
        start_motion(gCameraPos - 9, motion, 0xB1, 0xA, 0x4B, 2);
        return;
    case 5:
        switch (gCurEffectOwner->owner->rows[gCurEffectOwner->row].kind) {
        case 1:
            start_ambient_effect(3, impactPos, focusIndex, 1, 0x6E);
            play_sound(0xC1, gCameraPos, 0);
            start_motion(gCameraPos - 9, motion, 0xB1, 0xA, 0x4B, 2);
            return;
        case 3:
            start_motion(gCamera, motion, pick_random_impact_motion(), 0xA, 0x4B, 2);
            start_ambient_effect(5, impactPos, focusIndex, 0, 0x6E);
            return;
        default:
            start_motion(gCamera, motion, pick_random_impact_motion(), 0xA, 0x4B, 2);
            start_ambient_effect(5, impactPos, focusIndex, 0, 0x6E);
            return;
        }
    default:
        play_sound(0xC0, gCameraPos, 0);
        start_ambient_effect(kind, impactPos, focusIndex, 0, 0x6E);
        /* gCameraPos - 9 (in s32 units) is 36 bytes back: exactly &gCamera. */
        start_motion(gCameraPos - 9, &gCameraMotion, pick_random_impact_motion(), 0xA, 0x4B, 2);
        return;
    }
}
