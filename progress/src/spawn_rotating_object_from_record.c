void *spawn_object();
s32 activate_shape_entities();
s32 set_active_model();
extern char gActorInfoTable[];
extern s32 gObjectList;

/* Spawn record for a placed object: a float position, whole-degree
 * rotation angles, the owner/time passed to spawn_object, and the
 * model id made active before spawning. */
typedef struct {
    unsigned char pad_0[4];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    s32 rot_x_degrees;
    s32 rot_y_degrees;
    s32 owner;
    s32 time;
    unsigned char pad_20[4];
    s16 model_id;
} SpawnRecord;

/**
 * Spawns the object described by a spawn record at its position with the given type (also the index
 * into the definition table at gActorInfoTable): wraps the record's yaw into range, makes its model active,
 * then activates the spawned object's shape entities. Always returns 1.
 */
s32 spawn_rotating_object_from_record(SpawnRecord *record, s32 object_type) {
    f32 position[3];
    f32 rotation[3];
    register f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 var_fv0;
    void *spawned_task;

    position[0] = record->pos_x;
    position[1] = record->pos_y;
    position[2] = record->pos_z;
    rotation[0] = (f32) record->rot_x_degrees;
    temp_fv0 = (f32) record->rot_y_degrees;
    rotation[1] = ((f32) record->rot_y_degrees);
    rotation[2] = 0.0f;
    temp_fv0f = rotation[2];
    if (temp_fv0 < rotation[2]) {
        do {
            temp_fv0_2 = rotation[1] + *(f32 *)0x20DC5C;
            rotation[1] = temp_fv0_2;
        } while (temp_fv0_2 < rotation[2]);
    }
    do { var_fv0 = rotation[1];
    temp_fv0f = *(f32 *)0x20DC60;
    if (var_fv0 >= temp_fv0f) {
        do {
            var_fv0 -= temp_fv0f;
            rotation[1] = var_fv0;
        } while (temp_fv0f <= var_fv0);
    }
    set_active_model(gObjectList, record->model_id, 1);
    spawned_task = spawn_object(position, rotation, object_type, record->owner, record->time, (object_type * 0x2C) + gActorInfoTable);
    if (spawned_task != NULL) {
        activate_shape_entities((*(s32 *)((char *)(spawned_task) + 8)));
    }
    return 1; } while (0);
}
