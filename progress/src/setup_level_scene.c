typedef struct { s8 a, b, c; } E8026EA40;
typedef struct { s32 unk0; s32 unk4; u8 pad[0x2C]; } T8026EA40;
typedef struct { u8 pad0[0x18]; s32 unk18; f32 unk1C; u8 pad20[4]; f32 x, y, z; u8 pad30[0x41]; u8 unk71; } O8026EA40;
typedef struct { u8 pad0[0x24]; f32 x, y, z, w; } P8026EA40;
typedef union { s32 w; u8 b[4]; } U8026EA40;
extern E8026EA40 gLevelStartInfo[];
extern s32 gLevelId;
extern s32 gNextLevelId;
extern s8 gAreaId;
extern s8 gEntryTotals[];
extern s32 gOverlayEffectAngle;
extern s32 gObjectList;
extern T8026EA40 gLevels[];
extern O8026EA40 gCamera;
extern U8026EA40 gSoundGroupIndex;
extern P8026EA40 *gCurrentLevel;
extern s32 gActiveModelId;
extern u8 gCameraMotion[];
extern s32 gCameraSnapFrames;
s32 is_level_zero_alternate_route_enabled(void);
void call_effect_channel_handler(s32, s32);
void start_screen_fade(s32, s32, s32, s32, s32);
void reset_level_entry_flags(void);
void setup_level_camera_and_actors(void);
void wait_pi_dma_done(void);
void send_audio_sound_request(s32, s32, s32, s32);
void set_active_model(s32, s32, s32);
void start_level_entry(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void clear_actor_slot(s32);
void place_level_camera_and_set_active_model(void);
void swap_spawned_object_values_by_area(void);
void clear_level_transition_state(void);

/**
 * Sets up the level-start scene for flagged levels: optionally redirects level 0 to level 4/area 0x13,
 * otherwise fades in, resets actor flags, loads the level's model, copies the gCurrentLevel start
 * position/yaw into the camera, clears both actor slots and starts the camera motions. Afterwards,
 * levels 6-8 and 10 get their area-specific camera/model fixups. Called from the scene update once its
 * timer (gCameraMotionCounter) reaches 0x12D.
 */
void setup_level_scene(void) {
    if (gLevelStartInfo[gLevelId].b == 1) {
        if (is_level_zero_alternate_route_enabled() != 0) {
            call_effect_channel_handler(1, 0x1388);
            gNextLevelId = 4;
            gAreaId = 0x13;
            return;
        }
        start_screen_fade(1, 0x1E, 0, 0, 0);
        reset_level_entry_flags();
        if (gEntryTotals[1] == -1) {
            setup_level_camera_and_actors();
            return;
        }
        wait_pi_dma_done();
        send_audio_sound_request(0x28, -1, 1, 0x7F);
        gOverlayEffectAngle = 1;
        set_active_model(gObjectList, gLevels[gLevelId].unk4, 1);
        {
            s32 activeModelValue;
            gCamera.unk71 = gSoundGroupIndex.b[3];
            activeModelValue = *(s32 *)(void *)&gSoundGroupIndex;
            gCamera.x = gCurrentLevel->x;
            gCamera.y = gCurrentLevel->y;
            gCamera.z = gCurrentLevel->z;
            gCamera.unk1C = gCurrentLevel->w;
            gActiveModelId = activeModelValue;
            gCamera.unk18 = 0;
        }
        start_level_entry(gEntryTotals[1]);
        start_motion(&gCamera, gCameraMotion, 0, 0xA, 0, 2);
        clear_actor_slot(0);
        clear_actor_slot(1);
        start_motion(&gCamera, gCameraMotion, -1, 0xA, 0, 0);
        start_motion(&gCamera, gCameraMotion, -1, 0xA, 0, 1);
        call_effect_channel_handler(1, 0x1388);
        gCameraSnapFrames = 4;
    }
    switch (gLevelId) {
    case 10:
        place_level_camera_and_set_active_model();
        swap_spawned_object_values_by_area();
        clear_level_transition_state();
        break;
    case 6:
    case 7:
    case 8:
        place_level_camera_and_set_active_model();
        clear_level_transition_state();
        break;
    }
}

