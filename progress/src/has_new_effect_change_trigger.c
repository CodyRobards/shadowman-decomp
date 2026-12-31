typedef struct { s32 cond; s32 flag; u8 code[2]; u8 pad[2]; } EffectChangeTrigger;
extern EffectChangeTrigger gEffectChangeTriggers[];
extern s32 gLastEffectChangeTrigger;
s32 flag_list_met(s32);

/**
 * Probes the effect-change trigger table for a newly satisfied entry:
 * scans entries until the empty (cond == 0) terminator and, at the first
 * entry whose condition flag list holds (flag_list_met), returns whether
 * that entry differs from gLastEffectChangeTrigger - the trigger last
 * fired by select_next_effect_on_change (reset to -1 on level load).
 * Returns 0 when no entry holds or the holding entry is that same last
 * trigger. update_actor_reaction_timers calls this to decide whether to
 * start the actor's reaction motion and sound.
 */
s32 has_new_effect_change_trigger(void) {
    s32 entryIndex;
    for (entryIndex = 0; gEffectChangeTriggers[entryIndex].cond != 0; entryIndex++) {
        if (flag_list_met(gEffectChangeTriggers[entryIndex].cond) != 0) {
            return entryIndex != gLastEffectChangeTrigger;
        }
    }
    return 0;
}
