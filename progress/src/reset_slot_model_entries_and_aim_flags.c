extern unsigned short gSlotModelEntryIds[];
extern char gSlotAimEffectSpawned[];
void reset_slot_model_entries_and_aim_flags(void) { gSlotModelEntryIds[1] = 0xFFFF; gSlotModelEntryIds[0] = 0xFFFF; gSlotAimEffectSpawned[0] = 0; gSlotAimEffectSpawned[1] = 0; }

