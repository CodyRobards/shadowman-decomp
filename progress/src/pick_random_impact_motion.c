s32 random_next(void);

/**
 * Picks one of five camera-impact motion ids at random (random_next() % 5): 0x4F for roll 0 (also the
 * default) or 0xAC-0xAF for rolls 1-4, and returns it. play_camera_impact passes the result to
 * start_motion as the motion to play.
 */
s32 pick_random_impact_motion(void) {
    s32 motionId;
    switch (random_next() % 5) {
    case 0:
    default:
        motionId = 0x4F;
        break;
    case 1:
        motionId = 0xAC;
        break;
    case 2:
        motionId = 0xAD;
        break;
    case 3:
        motionId = 0xAE;
        break;
    case 4:
        motionId = 0xAF;
        break;
    }
    return motionId;
}

