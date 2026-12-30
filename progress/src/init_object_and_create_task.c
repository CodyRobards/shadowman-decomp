typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0xC];
    s32 field0C;
    s32 field10;
    s32 field14;
    Vec rotation;
    Vec position;
    s32 field30;
    f32 matrix[12];
    s32 field64;
    s32 field68;
    s32 field6C;
    u8 pad70;
    u8 soundGroupIndex;
    u8 pad72[8];
    s16 behaviourId;
    s16 pad7C;
    s16 field7E;
    s32 field80;
    s32 field84;
} TaskObject;
extern s32 gSoundGroupIndex;
void create_task(s32, TaskObject *, s32, s32, s32);
void build_matrix(Vec *, Vec *, Vec *);
TaskObject *alloc_object(void);
s32 *get_sound_group_list_heads(void);

/**
 * Allocate a task object, initialise it from a position and a rotation,
 * and schedule it on the current sound group's task list.
 *
 * The object's rotation (+0x18, from the second argument) and position
 * (+0x24, from the first) are copied in, its state words and pointers
 * are cleared, the behaviour id (+0x7A) and sound group index (+0x71)
 * are stored, and build_matrix fills the matrix at +0x34 from the
 * rotation and position. Finally create_task appends the object to
 * the list headed by get_sound_group_list_heads()[gSoundGroupIndex],
 * passing through the caller's third argument.
 */
void init_object_and_create_task(Vec *position, Vec *rotation, s32 taskArgument, s16 behaviourId) {
    TaskObject *taskObject = alloc_object();
    taskObject->position.x = position->x;
    taskObject->position.y = position->y;
    taskObject->position.z = position->z;
    taskObject->rotation.x = rotation->x;
    taskObject->rotation.y = rotation->y;
    taskObject->rotation.z = rotation->z;
    taskObject->field0C = 0;
    taskObject->field10 = 0;
    taskObject->field14 = 0;
    taskObject->field64 = 0;
    taskObject->field80 = 0;
    taskObject->field84 = 0;
    taskObject->field68 = 0;
    taskObject->field6C = 0;
    taskObject->field30 = 0;
    taskObject->field7E = 0;
    taskObject->behaviourId = behaviourId;
    taskObject->soundGroupIndex = gSoundGroupIndex;
    build_matrix(&taskObject->rotation, taskObject->matrix, &taskObject->position);
    create_task(get_sound_group_list_heads()[gSoundGroupIndex], taskObject, taskArgument, 0, 0x2000);
}
