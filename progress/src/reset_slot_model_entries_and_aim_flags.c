extern unsigned short gSlotModelEntryIds[];
extern char gSlotAimEffectSpawned[];
/**
 * Clears both slots: sets each slot model entry ID to 0xFFFF (none) and each slot aim-effect-spawned
 * flag to 0.
 */
void reset_slot_model_entries_and_aim_flags(void) { gSlotModelEntryIds[1] = 0xFFFF; gSlotModelEntryIds[0] = 0xFFFF; gSlotAimEffectSpawned[0] = 0; gSlotAimEffectSpawned[1] = 0; }

