s32 update_level_gauges(s16);
extern s16 D_00209890[];
extern s32 gLevelId;
extern s8 gLevelGaugeState[];

void set_hud_alpha(s32 arg0) {
    s8 *p;
    u8 temp_s1;

    p = gLevelGaugeState;
    temp_s1 = p[0x6B];
    *(s32 *)(p + 0x68) = arg0 & 0xFF;
    *(s32 *)(p + 0x2C) = 0xB4;
    *(s32 *)(p + 0x34) = 0xB4;
    *(s32 *)(p + 0x24) = 0xB4;
    *(s32 *)(p + 0x3C) = 0xB4;
    *(s32 *)(p + 0x1C) = 0xB4;
    *(s32 *)(p + 0x28) = 1;
    *(s32 *)(p + 0x30) = 1;
    *(s32 *)(p + 0x20) = 1;
    *(s32 *)(p + 0x38) = 1;
    *(s32 *)(p + 0x18) = 1;
    update_level_gauges(D_00209890[gLevelId * 26 + 4]);
    *(s32 *)(p + 0x68) = temp_s1 & 0xFF;
}
