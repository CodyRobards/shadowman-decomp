/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern void *gMatchedSpawnTask;
extern s32 gWantedSpawnId;

/**
 * Visit a spawned object's task: if the object's spawn-sequence id (the s16 at object+0x72, stamped
 * from the spawn counter in spawn_object) equals gWantedSpawnId, remember this task in
 * gMatchedSpawnTask. Called through a table, like the neighbouring camera-object helpers.
 */
void remember_task_for_spawn_id(void *task) {
    if (M2C_FIELD(M2C_FIELD(task, void **, 8), s16 *, 0x72) == gWantedSpawnId) {
        gMatchedSpawnTask = task;
    }
}

