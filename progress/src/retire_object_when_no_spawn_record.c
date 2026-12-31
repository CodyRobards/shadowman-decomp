extern s32 play_sound(s32, void *, s32);
extern void retire_actor(void *);
extern void call_effect_channel_handler(s32, s32);
extern s32 find_object_spawn_arg(void *);
extern void register_actor_spawn(void *, s32);
extern u16 gCameraMotionMode;
extern char gCameraPos[];

/**
 * Retires a spawned-object entry that has no spawn record: if camera motion
 * mode bit 2 is clear and no level spawn record matches the position of the
 * entry's object (entry+8, whose position floats sit at body+0x24; see
 * sibling retire_object_when_near_camera_d0), it plays sound 0xEC at the
 * camera position, retires the entry, notifies effect channel 8 with
 * argument 1, and registers a spawn record at the object's position with
 * spawn argument 0. The object pointer is loaded before the guards, as in
 * the original.
 */
typedef struct NoSpawnObjectBody {
    u8 pad00[0x24];
    f32 position[3];
} NoSpawnObjectBody;
typedef struct NoSpawnObjectEntry {
    u8 pad00[8];
    NoSpawnObjectBody *object;
} NoSpawnObjectEntry;

void retire_object_when_no_spawn_record(NoSpawnObjectEntry *entry) {
    NoSpawnObjectBody *object = entry->object;

    if (!(gCameraMotionMode & 4) && find_object_spawn_arg(object) == -1) {
        play_sound(0xEC, gCameraPos, 0);
        retire_actor(entry);
        call_effect_channel_handler(8, 1);
        do { register_actor_spawn(object, 0); } while (0);
    }
}
