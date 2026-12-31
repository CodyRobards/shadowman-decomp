extern int gLevelGaugeState[];
/**
 * Reset the level gauge values for a fresh start (called from clear_entry_totals when gauges are reset
 * and from init_game_mode): sets the three words at gLevelGaugeState+0x6C/+0x70/+0x74 to 5000, 5000
 * and 10000, and zeroes the seven words at +0x78 through +0x90. The +0x6C word is the slot
 * get_state_value/set_state_value read back as word 27 of entry 0; the individual roles of the
 * remaining words are not yet pinned down (neighbouring gauge code reads value words in the
 * +0x78..+0x90 range) so they stay indexed by byte offset.
 */
void init_level_gauge_values(void) {
    gLevelGaugeState[0x6C/4] = 0x1388;
    gLevelGaugeState[0x70/4] = 0x1388;
    gLevelGaugeState[0x74/4] = 0x2710;
    gLevelGaugeState[0x78/4] = 0;
    gLevelGaugeState[0x7C/4] = 0;
    gLevelGaugeState[0x80/4] = 0;
    gLevelGaugeState[0x88/4] = 0;
    gLevelGaugeState[0x84/4] = 0;
    gLevelGaugeState[0x90/4] = 0;
    gLevelGaugeState[0x8C/4] = 0;
}

