typedef struct { s16 id; u8 pad[1]; u8 flags; u8 rest[28]; } E;
extern E gMenuEntries[];

/**
 * Reports whether the given task id (0x19 is aliased to 7) has an entry in the 0x1E-entry task table
 * whose flags byte has any of bits 0x38 set (running/active); returns 0 when no entry matches. Callers
 * gate effects, spawning, camera and menu setup on it.
 */
s32 task_is_active(s32 taskId) {
    s32 index;
    E *entry;
    if (taskId == 0x19) {
        taskId = 7;
    }
    index = 0;
    entry = gMenuEntries;
    for (; index < 0x1E; index++, entry++) {
        if (entry->id == taskId) {
            return (entry->flags & 0x38) != 0;
        }
    }
    return 0;
}

