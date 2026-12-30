s32 queue_sound();
s32 func_80108B30();
s32 start_motion();
s32 get_state_value();
s32 call_effect_channel_handler();
extern char gCameraMotion[];
extern char gCamera[];

void play_gauge_threshold_sound_and_start_camera_motion(void) {
    s32 snd;
    if (func_80108B30() == 0) {
        switch (get_state_value(0)) {
        case 0x1388:
            snd = 0x56;
            break;
        case 0x1770:
            snd = 0x57;
            break;
        case 0x1B58:
            snd = 0x58;
            break;
        case 0x1F40:
            snd = 0x59;
            break;
        case 0x2328:
            snd = 0x5A;
            break;
        default:
            goto tail;
        }
        queue_sound(snd, 0x3F, 0x7FFF);
tail:
        start_motion(gCamera, gCameraMotion, 0, 0xA, 0x28, 2);
        call_effect_channel_handler(0, 0x3E8);
    }
}

