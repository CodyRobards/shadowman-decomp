s32 queue_sound();
s32 sound_effect_suppression_active();
s32 start_motion();
s32 get_state_value();
s32 call_effect_channel_handler();
extern char gCameraMotion[];
extern char gCamera[];

/**
 * Camera-script action (called through a table): when sound_effect_suppression_active() returns 0, plays sound 0x56-0x5A
 * if the level gauge value is exactly 5000, 6000, 7000, 8000 or 9000, then starts camera motion 2 on
 * the camera-motion state and notifies effect channel 0 with value 1000.
 */
void play_gauge_threshold_sound_and_start_camera_motion(void) {
    s32 soundId;
    if (sound_effect_suppression_active() == 0) {
        switch (get_state_value(0)) {
        case 0x1388:
            soundId = 0x56;
            break;
        case 0x1770:
            soundId = 0x57;
            break;
        case 0x1B58:
            soundId = 0x58;
            break;
        case 0x1F40:
            soundId = 0x59;
            break;
        case 0x2328:
            soundId = 0x5A;
            break;
        default:
            goto tail;
        }
        queue_sound(soundId, 0x3F, 0x7FFF);
tail:
        start_motion(gCamera, gCameraMotion, 0, 0xA, 0x28, 2);
        call_effect_channel_handler(0, 0x3E8);
    }
}

