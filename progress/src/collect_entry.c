typedef struct { s32 bitIndex; s32 spiritObject; } CollectedEntry;
typedef struct { u8 pad0; u8 collectedInLevel; } EntryCountByLevel;
typedef struct { u8 pad0[0x28]; u16 totalCollected; } EntryTotals;
extern u8 gSaveMenuState[];
extern u16 gCameraMotionMode;
extern CollectedEntry gEntryTable[];
extern s32 gLevelId;
extern EntryCountByLevel entryStats[];
extern EntryTotals gEntryTotals;
extern s32 gEntryLevelThresholds[];
extern u8 gCameraMotion[];
extern u8 gCameraPos[];
void receive_reply_is_zero(void *);
void send_channel_stop_message(void);
void set_collected_entry_bit(s32);
s32 get_state_value(s32);
void set_state_value(s32, s32);
void play_sound(s32, void *, s32);
void set_camera_mode(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void queue_sound(s32, s32, s32);
void trigger_collect_entry_effect(s32);
void set_flag(s32);

/**
 * Registers a collected spirit: finds its entry by the spirit object pointer
 * (passed in as an integer key), sets the entry's collected bit and bumps the
 * per-level and total collected counts. It then recomputes the collection
 * level from the total against the threshold table (stored as level * 1000 in
 * state value 3); if the level increased it plays the higher sound/camera
 * motion and returns 1, otherwise the lower variant and 0. Finally it spawns
 * the collect particle effect with a screen freeze/fade and sets flags 9 and,
 * at level 2 or more, 0x16. Does nothing while camera-motion flag 4 is set.
 * Called by update_spirit when the camera touches a dormant spirit.
 */
s32 collect_entry(s32 spiritObject) {
    s32 collectionLevel = 0;
    s32 leveledUp;
    s32 index;
    s32 previousGauge;

    receive_reply_is_zero(gSaveMenuState);
    send_channel_stop_message();
    leveledUp = 0;
    if (!(gCameraMotionMode & 4)) {
        for (index = 0; index < 20; index++) {
            if (gEntryTable[index].spiritObject == spiritObject) {
                set_collected_entry_bit(gEntryTable[index].bitIndex);
                if (gLevelId >= 16) {
                    entryStats[gLevelId - 16].collectedInLevel++;
                } else {
                    entryStats[gLevelId].collectedInLevel++;
                }
                break;
            }
        }
        gEntryTotals.totalCollected++;
        previousGauge = get_state_value(3);
        for (index = 0; index < 10; index++) {
            if (gEntryTotals.totalCollected >= gEntryLevelThresholds[index]) {
                collectionLevel = index + 1;
            }
        }
        set_state_value(3, collectionLevel * 1000);
        if (previousGauge != get_state_value(3)) {
            play_sound(0xDA, gCameraPos, 0);
            set_camera_mode(1);
            start_motion(gCameraPos - 0x24, gCameraMotion, 0x8F, 10, 0, 2);
            leveledUp = 1;
            queue_sound(0x6F, 0x3F, 0x7FFF);
        } else {
            play_sound(0xD9, gCameraPos, 0);
            set_camera_mode(0);
            start_motion(gCameraPos - 0x24, gCameraMotion, 0x39, 10, 0, 2);
            queue_sound(0x71, 0x3F, 0x7FFF);
        }
        trigger_collect_entry_effect(leveledUp);
        set_flag(9);
        if (collectionLevel >= 2) {
            set_flag(0x16);
        }
    }
    return leveledUp;
}
