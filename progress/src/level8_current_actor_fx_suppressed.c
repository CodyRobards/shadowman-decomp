extern s32 D_800458F0[2];
extern s32 gLevelId;
s32 level8_current_actor_fx_suppressed(void)
{
    if (D_800458F0[0] == 1 && gLevelId == 8) {
        if ((u32)(D_800458F0[1] - 15) < 2)
            return 1;
    }
    return 0;
}
