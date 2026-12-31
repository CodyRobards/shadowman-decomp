typedef struct { int a; int b; int c; char pad[0x50]; } Ent;
extern char D_002462B0[];
extern int gZoneTriggerCount;
extern Ent gZoneTriggers[];
void spawn_zone_trigger_task(Ent *);
void acquire_and_remember_asset_entry(int, int, char *);

/**
 * Acquire the level's zone-trigger asset via acquire_and_remember_asset_entry (loader D_002462B0, i.e.
 * load_event_records_from_stream), which appends new records to gZoneTriggers. Then spawn a
 * per-trigger task for each newly loaded trigger (from the count captured before the load) and clear
 * its word at +8. Always returns 1; called from load_level.
 */
int load_and_spawn_zone_triggers(int archive, short entryId) {
    int start = gZoneTriggerCount;
    int triggerIndex;
    Ent *trigger;
    acquire_and_remember_asset_entry(archive, entryId, D_002462B0);
    triggerIndex = start;
    if (triggerIndex < gZoneTriggerCount) {
        Ent *b = gZoneTriggers; trigger = &b[triggerIndex];
        do {
            spawn_zone_trigger_task(trigger);
            trigger->c = 0;
            trigger++;
            triggerIndex++;
        } while (triggerIndex < gZoneTriggerCount);
    }
    return 1;
}

