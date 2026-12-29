s32 randomNext(void);

s32 pick_random_impact_motion(void) {
    s32 r;
    switch (randomNext() % 5) {
    case 0:
    default:
        r = 0x4F;
        break;
    case 1:
        r = 0xAC;
        break;
    case 2:
        r = 0xAD;
        break;
    case 3:
        r = 0xAE;
        break;
    case 4:
        r = 0xAF;
        break;
    }
    return r;
}

