/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 set_mem(void *, s32, s32);    /* extern */

/**
 * Pushes an embedded 0x48-byte record onto the owner's singly linked list (head pointer at
 * owner+0x104): zeroes the record, links record+0 to the old head, stores *data in both record+4 and
 * record+8, stores data itself at record+0xC, and makes the record the new head.
 */
void prepend_record_to_owner_list(void *owner, void *record, s32 *data) {
    s32 dataValue;

    set_mem(record, 0, 0x48);
    (*(void **)((char *)(record) + 0)) = (void *) (*(void **)((char *)(owner) + 0x104));
    (*(s32 **)((char *)(record) + 0xC)) = data;
    dataValue = *data;
    (*(s32 *)((char *)(record) + 8)) = dataValue;
    (*(s32 *)((char *)(record) + 4)) = dataValue;
    (*(void **)((char *)(owner) + 0x104)) = record;
}

