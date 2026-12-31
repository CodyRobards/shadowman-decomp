typedef struct { f32 x, y, z; } PivotVec3;
typedef struct { s32 mode; PivotVec3 pivotPos; f32 angle; s32 soundNode; } RotatingSwingData;
typedef struct { u8 pad0[0x24]; PivotVec3 position; u8 pad30[4]; u8 rotationMatrix[0x38]; RotatingSwingData *swingData; u8 pad70[0xA]; s16 triggerFlag; } RotatingObject;
typedef struct { u8 pad0[8]; RotatingObject *object; } RotatingObjectTask;
s8 *set_mem(void *, s8, s32);
void transform_vec_by_matrix(void *, void *, void *);
s32 play_sound_at(void *, s32, s32);
void register_spawn_at(void *, s32);

/**
 * Per-frame update for an object that swings around a fixed pivot.
 *
 * Mode 0 initialises the swing from the object's trigger flag and start
 * angle; mode 1 waits for flag==1, then registers the pivot as a spawn
 * point and starts swinging (with sound 0xED); modes 2 and 3 sweep the
 * angle up toward the maximum constant and back down to zero, reversing
 * at each end. Every frame the object's position is set to the pivot
 * plus the offset rotated by -angle through its rotation matrix.
 */
void update_pivot_swing_object(RotatingObjectTask *task) {
    PivotVec3 rotationVec;
    PivotVec3 rotatedOffset;
    RotatingObject *object;
    RotatingSwingData *swing;

    set_mem(&rotationVec, 0, sizeof(rotationVec));
    object = task->object;
    swing = object->swingData;
    switch (swing->mode) {
    case 0:
        swing->mode = (object->triggerFlag == 0) ? 3 : 1;
        if (object->triggerFlag == 0x7F) swing->mode = 3;
        swing->pivotPos = object->position;
        swing->angle = 0.0f;
        object->triggerFlag = 0;
        swing->angle = *(f32 *)0x203878;
        rotationVec.z = -swing->angle;
        transform_vec_by_matrix(&rotationVec, &rotatedOffset, object->rotationMatrix);
        object->position.x = swing->pivotPos.x + rotatedOffset.x;
        object->position.y = swing->pivotPos.y + rotatedOffset.y;
        object->position.z = swing->pivotPos.z + rotatedOffset.z;
        if (swing->mode == 3)
            swing->soundNode = play_sound_at(&object->position, 0x7F, 0xED);
        break;
    case 1:
        if (object->triggerFlag == 1) {
            register_spawn_at(&swing->pivotPos, 0x7F);
            swing->mode = 3;
            swing->soundNode = play_sound_at(&object->position, 0x7F, 0xED);
        }
        break;
    case 2:
        swing->angle += gFrameDelta * *(f32 *)0x20387C;
        if (*(f32 *)0x203880 < swing->angle) {
            swing->angle = *(f32 *)0x203880;
            swing->mode = 3;
        }
        rotationVec.z = -swing->angle;
        transform_vec_by_matrix(&rotationVec, &rotatedOffset, object->rotationMatrix);
        object->position.x = swing->pivotPos.x + rotatedOffset.x;
        object->position.y = swing->pivotPos.y + rotatedOffset.y;
        object->position.z = swing->pivotPos.z + rotatedOffset.z;
        break;
    case 3:
        swing->angle -= gFrameDelta * *(f32 *)0x203884;
        if (swing->angle < 0.0f) {
            swing->angle = 0.0f;
            swing->mode = 2;
        }
        rotationVec.z = -swing->angle;
        transform_vec_by_matrix(&rotationVec, &rotatedOffset, object->rotationMatrix);
        object->position.x = swing->pivotPos.x + rotatedOffset.x;
        object->position.y = swing->pivotPos.y + rotatedOffset.y;
        object->position.z = swing->pivotPos.z + rotatedOffset.z;
        break;
    }
}
