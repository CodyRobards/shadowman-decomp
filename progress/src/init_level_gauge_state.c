typedef struct {
    s32 enabled;
    s32 value;
} LevelGaugeSlotInit;

typedef struct {
    f32 x;
    f32 y;
    s32 field_08;
    s32 *menuAsset0;
    s32 *textureIds;
    s32 flags;
    LevelGaugeSlotInit slots[5];
    u8 scratch[0x28];
} LevelGaugeStateInit;

extern LevelGaugeStateInit gLevelGaugeState;
extern u8 gMenuArchive[];
extern u8 gLevelGaugeFrameBuffers[];
extern u8 gLevelGaugePart1DefaultOn;
s32 *load_relocated_archive_entry();
void set_level_gauge_flag();
void set_mem();

/**
 * Set up the level gauge for a level load (called from load_level with the
 * gauge's screen position): stores the position, zeroes field_08, loads the
 * gauge's menu assets (entry 0, plus entry 2 or 3 depending on the level's
 * variant byte), turns on gauge flags 0x02..0x10 (flag 0x01 follows
 * gLevelGaugePart1DefaultOn), resets the five gauge slots to (1, 0xB4) and
 * clears the gauge scratch area and frame buffers. Always returns 1. The
 * third argument (64.0f from load_level) is never read.
 */
s32 init_level_gauge_state(f32 gaugeX, f32 gaugeY, s32 unused, u8 assetVariant) {
    LevelGaugeStateInit *state;

    gLevelGaugeState.x = gaugeX;
    gLevelGaugeState.y = gaugeY;
    gLevelGaugeState.field_08 = 0;
    if (assetVariant == 0) {
        gLevelGaugeState.textureIds = load_relocated_archive_entry(gMenuArchive, 2, 0);
    } else {
        gLevelGaugeState.textureIds = load_relocated_archive_entry(gMenuArchive, 3, 0);
    }
    {
        s32 *asset0 = load_relocated_archive_entry(gMenuArchive, 0, 0);
        state = &gLevelGaugeState;
        state->menuAsset0 = asset0;
    }
    set_level_gauge_flag(1, gLevelGaugePart1DefaultOn);
    set_level_gauge_flag(2, 1);
    set_level_gauge_flag(4, 1);
    set_level_gauge_flag(8, 1);
    set_level_gauge_flag(0x10, 1);
    state->slots[0].enabled = 1;
    state->slots[0].value = 0xB4;
    state->slots[4].enabled = 1;
    state->slots[4].value = 0xB4;
    state->slots[1].enabled = 1;
    state->slots[1].value = 0xB4;
    state->slots[2].enabled = 1;
    state->slots[2].value = 0xB4;
    state->slots[3].enabled = 1;
    state->slots[3].value = 0xB4;
    set_mem(state->scratch, 0, 0x28);
    set_mem(gLevelGaugeFrameBuffers, 0, 0x400);
    return 1;
}
