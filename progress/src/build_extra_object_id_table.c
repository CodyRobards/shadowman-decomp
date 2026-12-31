s32 *mem_block_alloc_zeroed();
s32 set_mem();
void *find_object_by_id();
extern s32 *gExtraObjectListIds;
extern s32 gHighestModelEntryIndex;
extern s32 gObjectList;

/**
 * Lazily builds gExtraObjectListIds (one 8-word row per object index): for each object, starts its row
 * filled with -1 and collects the deduplicated object ids referenced by the object's sub-table entries
 * (stride 0x1C, first word zero) that are below the entry count. Returns the cached table on later
 * calls.
 */
s32 *build_extra_object_id_table(void) {
char *writePtr;

    char *rowPtr;
    int __repair_literal;
    s32 entryCount;
    s32 index;
    s32 objectId;
    s32 count;
    s32 found;
    void *object;
    void *subTable;
    s32 entryOffset;

    if (gExtraObjectListIds == NULL) {
        entryCount = gHighestModelEntryIndex + 1;
        {
            s32 zero = 0;
            rowPtr = (char *)mem_block_alloc_zeroed(entryCount << 5, 2, zero);
            objectId = zero;
        }
        gExtraObjectListIds = (s32 *)rowPtr;
        if (entryCount > 0) {
            do {
                object = find_object_by_id(gObjectList, objectId);
                if (object == NULL) goto next_record;
                {
                    subTable = *(void **)((char *)object + 0x6C);
                    set_mem(rowPtr, -1, 0x20);
                    if (subTable != NULL) {
                        count = 0;
                        index = 0;
__repair_literal = 0;

                        if (*(s16 *)((char *)subTable + 0x22) > __repair_literal) {
                            entryOffset = 0;
                            writePtr = rowPtr;
                            do {
                                s16 *e = (s16 *)(entryOffset + *(s32 *)((char *)subTable + 0xC));
                                if (e[0] == 0) {
                                    s32 f;
                                    s32 q;
                                    f = q = 0;
                                    if (count > 0) {
                                        s32 value = e[1];
                                        char *p = rowPtr;
                                        do {
                                            if (*(s32 *)p == value) {
                                                f = 1;
                                            }
                                            q += 1;
                                            p += 4;
                                        } while (q < count);
                                    }
                                    if (f == 0) {
                                        s16 v = *(s16 *)(entryOffset + *(s32 *)((char *)subTable + 0xC) + 2);
                                        if (v < entryCount) {
                                            *(s32 *)writePtr = v;
                                            writePtr += 4;
                                            count += 1;
                                        }
                                    }
                                }
                                entryOffset += 0x1C;
                                index += 1;
                            } while (index < *(s16 *)((char *)subTable + 0x22));
                        }
                    }
                }
next_record:
                objectId += 1;
                rowPtr += 0x20;
            } while (objectId < entryCount);
        }
    }
    return gExtraObjectListIds;
}

