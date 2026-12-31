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

/**
 * Dispatches an object's records once: if the task-list head at owner+0x84 is still unmarked (code 0),
 * marks it 1 and walks the list calling the handler stored at +0x14 in each record whose task code is
 * 0x4556 (the tag create_record_task uses) and whose state word at +8 is not 4. update_object_records
 * calls this for every table record's owner, so the head mark stops a shared owner's list being
 * dispatched repeatedly.
 */
void dispatch_owner_record_tasks(void *owner) {
    M2C_UNK (*temp_v0_2)(void *);
    void *record;
    void *temp_v0;
    void *taskNode;

    temp_v0 = M2C_FIELD(owner, void **, 0x84);
    if ((temp_v0 != NULL) && (M2C_FIELD((taskNode = temp_v0), s16 *, 0x14) == 0)) {
        M2C_FIELD(taskNode, s16 *, 0x14) = 1;
        do {
            if (M2C_FIELD(taskNode, s16 *, 0x14) == 0x4556) {
                record = M2C_FIELD(taskNode, void **, 8);
                if (M2C_FIELD(record, s32 *, 8) != 4) {
                    temp_v0_2 = M2C_FIELD(record, M2C_UNK (**)(void *), 0x14);
                    if (temp_v0_2 != NULL) {
                        temp_v0_2(record);
                    }
                }
            }
            taskNode = M2C_FIELD(taskNode, void **, 0);
        } while (taskNode != NULL);
    }
}

