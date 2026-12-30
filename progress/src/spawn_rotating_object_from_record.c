/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

void *spawn_object();
s32 activate_shape_entities();
s32 set_active_model();
extern char D_203A10[];
extern s32 gObjectList;

typedef struct { unsigned char pad_0[4]; float field_4; float field_8; float field_C; int field_10; int field_14; int field_18; int field_1C; unsigned char pad_20[4]; short field_24; } __repair_record_arg0;
/**
 * Spawns the object described by a spawn record at its position with the given type (also the index
 * into the definition table at D_203A10): wraps the record's yaw into range, makes its model active,
 * then activates the spawned object's shape entities. Always returns 1.
 */
s32 spawn_rotating_object_from_record(void *record, s32 object_type) {
    f32 position[3];
    f32 rotation[3];
    register f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 var_fv0;
    void *spawned_task;

    position[0] = ((__repair_record_arg0*)record)->field_4;
    position[1] = ((__repair_record_arg0*)record)->field_8;
    position[2] = ((__repair_record_arg0*)record)->field_C;
    rotation[0] = (f32) ((__repair_record_arg0*)record)->field_10;
    temp_fv0 = (f32) ((__repair_record_arg0*)record)->field_14;
    rotation[1] = ((f32) ((__repair_record_arg0*)record)->field_14);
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
    set_active_model(gObjectList, ((__repair_record_arg0*)record)->field_24, 1);
    spawned_task = spawn_object(position, rotation, object_type, ((__repair_record_arg0*)record)->field_18, ((__repair_record_arg0*)record)->field_1C, (object_type * 0x2C) + D_203A10);
    if (spawned_task != NULL) {
        activate_shape_entities((*(s32 *)((char *)(spawned_task) + 8)));
    }
    return 1; } while (0);
}

