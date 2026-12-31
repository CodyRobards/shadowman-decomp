#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
void send_audio_sound_request(s32, s32, s32, s32);
void wait_pi_dma_done(void);
void reset_active_entities(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void clear_actor_slot(s32);
void call_effect_channel_handler(s32, s32);
void set_active_model(s32, s32, s32);
extern u8 gLevels[];
extern s32 gActiveModelId;
extern s32 D_800305F8;
extern s32 gOverlayEffectAngle;
extern void *gCurrentLevel;
extern u8 gCurrentSoundGroup;
extern s32 gObjectList;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;
extern s32 gLevelId;
extern u8 gCameraMotion[];
extern u8 gCamera[];

/* Alternate level-start setup (the gEntryTotals[1]==-1 path of
 * setup_level_scene): wait for the level DMA, send the start audio command,
 * adopt the entity pool described by gCurrentLevel and reset the active
 * entities, install this level's model, copy the level start position/yaw
 * into the camera, clear both actor slots (clear_actor_slot = set_slot_actor
 * (-1, slot)) and start the three camera motions. gCurrentSoundGroup is the top
 * byte of the gSoundGroupIndex word (cf. gCamera.unk71 in setup_level_scene). */
void setup_level_camera_and_actors(void) {
    s32 entityPool;
    u8 *camera;
    u8 *levelTable;
    u8 *levelEntry;

    wait_pi_dma_done();
    send_audio_sound_request(0x28, -1, 1, 0x7F);
    entityPool = M2C_FIELD(gCurrentLevel, s32 *, 0x10);
    gOverlayEffectAngle = 1;
    if (entityPool != 0) {
        gEntityPool = entityPool;
        gEntityPoolCount = M2C_FIELD(gCurrentLevel, s16 *, 0x1C);
        reset_active_entities(gCurrentLevel);
    }
    {
        s32 objectList = gObjectList;
        levelTable = gLevels;
        levelEntry = levelTable + gLevelId * 0x34;
        set_active_model(objectList, *(s32 *)(levelEntry + 4), 1);
    }
    camera = gCamera;
    camera[0x71] = gCurrentSoundGroup;
    *(f32 *)(camera + 0x24) = M2C_FIELD(gCurrentLevel, f32 *, 0x24);
    *(f32 *)(camera + 0x28) = M2C_FIELD(gCurrentLevel, f32 *, 0x28);
    *(f32 *)(camera + 0x2C) = M2C_FIELD(gCurrentLevel, f32 *, 0x2C);
    *(f32 *)(camera + 0x1C) = M2C_FIELD(gCurrentLevel, f32 *, 0x30);
    *(s32 *)(camera + 0x68) = 0;
    call_effect_channel_handler(1, 0x2710);
    D_800305F8 = 0;
    clear_actor_slot(0);
    clear_actor_slot(1);
    start_motion(gCamera, gCameraMotion, -1, 0xA, 0, 0);
    start_motion(gCamera, gCameraMotion, -1, 0xA, 0, 1);
    *(s32 *)(camera + 0x18) = 0;
    *(s32 *)(camera + 0x20) = 0;
    start_motion(gCamera, gCameraMotion, 0, 0xA, 0, 2);
    gActiveModelId = (s8) camera[0x71];
}
