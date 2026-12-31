typedef s8 s8_t;
extern void debug_trace_stub(s32, ...);
extern void set_entry_totals_from_table_entry(s32);
extern void set_entry_totals_from_timed_table(void);
extern void set_default_entry_totals(void);
extern void clear_entry_totals(s32);
extern void activate_default_entry_types(void);
extern s32 gEffectTableIndex;
extern s32 gQueuedActors;
extern s32 gEffectTriggerDone;
extern s32 gLastEffectChangeTrigger;
extern s8 gEntryTotals;
extern s8 gEffectState[];
extern u8 gGameMode;
extern u8 D_80000320;
extern u8 D_80000321;
extern u8 D_20A020[];

/* Level-load reset step (run from the reset_state_and_start_level reset sequence):
 * passes the ROM table D_20A020 to the empty variadic stub debug_trace_stub,
 * clears gLastEffectChangeTrigger, then resets the effect/entry state for
 * the current gGameMode: mode 0 clears the entry totals (keeping effect
 * state byte 0x8D as the clear argument), applies the default totals,
 * sets effect-state byte 0x8C to 2, clears both queued actors and copies
 * gEntryTotals into effect-state byte 0; mode 1 applies just the default
 * totals and byte 0x8C; mode 3 takes effect-state byte 0 from the byte at
 * 0x80000321, clears the totals and activates the default entry types;
 * modes 4 and 5 clear the totals and load them from the effect table
 * entry gEffectTableIndex or from the timed table, copying gEntryTotals
 * into byte 0. Finally clears gEffectTriggerDone and stores effect-state
 * byte 0 as a 16-bit value at 0x80000320. */
void reset_effect_state_by_game_mode(void) {
    u32 gameMode;
    debug_trace_stub(D_20A020);
    gLastEffectChangeTrigger = -1;
    gameMode = gGameMode;
    switch (gameMode) {
    case 0:
        gEffectState[1] = 0;
        clear_entry_totals((u8)gEffectState[0x8D]);
        set_default_entry_totals();
        gEffectState[0x8C] = 2;
        gEffectState[1] = 0;
        gQueuedActors = -1;
        *(s32 *)((u8 *)&gQueuedActors + 4) = -1;
        gEffectState[0] = gEntryTotals;
        break;
    case 1:
        set_default_entry_totals();
        gEffectState[0x8C] = 2;
        gEffectState[0] = gEntryTotals;
        break;
    case 3:
        gEffectState[0x8D] = 0;
        gEffectState[0] = D_80000321;
        clear_entry_totals(0);
        activate_default_entry_types();
        break;
    case 4:
        clear_entry_totals(0);
        set_entry_totals_from_table_entry(gEffectTableIndex);
        gEffectState[0] = gEntryTotals;
        break;
    case 5:
        clear_entry_totals(0);
        set_entry_totals_from_timed_table();
        gEffectState[0] = gEntryTotals;
        break;
    default:
        break;
    }
    gEffectTriggerDone = 0;
    *(s16 *)&D_80000320 = (s8)gEffectState[0];
}
