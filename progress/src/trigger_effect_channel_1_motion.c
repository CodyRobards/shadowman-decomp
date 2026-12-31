extern s32 gInputPressed;
extern u8 gCameraMotion[];
extern u8 gCameraPos[];
void init_effect_channel(s32, s32);
void reset_mark_count(void);
void play_indexed_sound(void *, s32);
void start_motion(void *, void *, s32, s32, s32, s32);

typedef struct { u8 pad[4]; u16 entryFlags; u8 pad2[0x32]; } Ent;
typedef struct { u8 pad[4]; s16 currentEntry; u8 pad2[0x2A]; Ent *entries; } Obj;

/**
 * Triggers the effect channel 1 motion when its input bit is pressed.
 * Channel 1 is reset every call; while gInputPressed bit 0x200 is set the
 * channel is switched on, the mark count is cleared, sound 4 plays at the
 * camera position, and motion 0xC7 (or 0xFF when the current motion
 * entry's flag bit 2 is clear) is started on the camera motion object.
 */
void trigger_effect_channel_1_motion(void) {
    init_effect_channel(1, 0);
    if (gInputPressed & 0x200) {
        init_effect_channel(1, 1);
        reset_mark_count();
        play_indexed_sound(gCameraPos, 4);
        if (((Obj *)gCameraMotion)->entries[((Obj *)gCameraMotion)->currentEntry].entryFlags & 4) {
            start_motion(gCameraPos - 0x24, gCameraMotion, 0xC7, 0xA, 0, 1);
        } else {
            start_motion(gCameraPos - 0x24, gCameraMotion, 0xFF, 0xA, 0, 1);
        }
    }
}
