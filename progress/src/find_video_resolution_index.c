extern s32 gOsTvType;
/**
 * Picks the VI resolution index for a screen size and the console TV type (gOsTvType): bit 0 set when
 * width > 320, bit 1 set when height exceeds 256 (NTSC, tvType 0) or 240 (other), plus 4 for tvType 0
 * or 8 for tvType 2 (PAL). Called by set_video_mode to choose the VI mode.
 */
s32 find_video_resolution_index(s32 width, s32 height)
{
    s32 resolutionIndex;
    s32 heightThreshold;
    s32 tvType;
    heightThreshold = 0xF0;
    do { tvType = gOsTvType; } while (0);
    if (tvType == 0) {
        heightThreshold = 0x100;
    }
    resolutionIndex = (width < 0x141) ^ 1;
    if (heightThreshold < height) {
        resolutionIndex += 2;
    }
    switch (tvType) {
    case 0:
        resolutionIndex += 4;
        break;
    case 1:
        break;
    case 2:
        resolutionIndex += 8;
        break;
    default:
        return resolutionIndex;
    }
    return resolutionIndex;
}
