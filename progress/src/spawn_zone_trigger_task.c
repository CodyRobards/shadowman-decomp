void *memBlockAllocZeroed(s32, s32, s32);
void create_task(s32 *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4);
s32 get_sound_group_list_heads(void);
extern char D_1006F0[];
extern char gZoneTriggerTaskStack[];

typedef struct { s32 w[6]; } __repair_words6;

/**
 * Spawns the per-trigger task for a zone trigger record: allocates a
 * 36-byte zeroed argument block, copies in the trigger's bytes at
 * +0x53/+0x57, an s8 looked up in the D_1006F0 table by the index at +0x58,
 * constants 0x7F and 0x32, and the 24 bytes at +0x10; sets the first byte
 * to 1 when the field at +0x44 is non-zero. It then creates the task on
 * the list head selected by the field at +0xC, with
 * gZoneTriggerTaskStack and 0x100.
 */
void spawn_zone_trigger_task(void *trigger) {
    void *taskArg;
    void *triggerRecord;

    triggerRecord = trigger;
    taskArg = memBlockAllocZeroed(0x24, 2, 0);
    (*(s8 *)((char *)(taskArg) + 0)) = 0;
    (*(s16 *)((char *)(taskArg) + 2)) = (s16) (s8) *((*(s32 *)((char *)(triggerRecord) + 0x58)) + D_1006F0);
    (*(u8 *)((char *)(taskArg) + 4)) = (u8) (*(u8 *)((char *)(triggerRecord) + 0x57));
    (*(u8 *)((char *)(taskArg) + 5)) = (u8) (*(u8 *)((char *)(triggerRecord) + 0x53));
    (*(s16 *)((char *)(taskArg) + 6)) = 0x7F;
    (*(s16 *)((char *)(taskArg) + 8)) = 0x32;
    (*(__repair_words6 *)((char *)(taskArg) + 0xC)) = *(__repair_words6 *) ((s8 *) triggerRecord + 0x10);
    (*(s8 *)((char *)(taskArg) + 1)) = 0;
    if ((*(s32 *)((char *)(triggerRecord) + 0x44)) != 0) {
        (*(s8 *)((char *)(taskArg) + 0)) = 1;
    }
    create_task((s32 *)(*(s32 *)(((*(s32 *)((char *)(triggerRecord) + 0xC)) * 4) + get_sound_group_list_heads())), taskArg, 0, gZoneTriggerTaskStack, 0x100);
}
