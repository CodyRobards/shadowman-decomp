/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s32 create_list_head(void *);                          /* extern */
M2C_UNK create_task(s32, void *, M2C_UNK, M2C_UNK, s32); /* extern */

/**
 * Queues a level object record as a task on its owner (the pointer at record+0xC): unless the owner's
 * short at +0x7A is 0x7F, lazily creates the owner's task list head at +0x84 if it is null, then
 * appends a task node carrying this record with payload id 0x4556 via create_task.
 */
void create_record_task(void *record) {
    void *owner;

    owner = M2C_FIELD(record, void **, 0xC);
    if (M2C_FIELD(owner, s16 *, 0x7A) != 0x7F) {
        if (M2C_FIELD(owner, s32 *, 0x84) == 0) {
            M2C_FIELD(owner, s32 *, 0x84) = create_list_head(record);
        }
        create_task(M2C_FIELD(owner, s32 *, 0x84), record, 0x4556, 0, 0);
    }
}

