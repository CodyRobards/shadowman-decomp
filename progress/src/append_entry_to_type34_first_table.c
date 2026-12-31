extern s16 gType3FirstTableCount;
extern s16 gType4FirstTableCount;
extern u16 gType3FirstTable[];
extern u16 gType4FirstTable[];

/**
 * Called through a table with an object type: case 3 appends the u16 reached through entryPtrPtr to
 * gType3FirstTable, case 4 appends it to gType4FirstTable, each only while its own count is below
 * 0x28, returning 1 for cases 3/4 and 0 otherwise. Parallel to append_entry_to_type34_second_table for
 * the second tables.
 */
s32 append_entry_to_type34_first_table(u16 **entryPtrPtr, s32 objectType) {
    s16 index;
    u16 value;
    switch (objectType) {
    case 3:
        index = gType3FirstTableCount;
        if (index < 0x28) {
            value = **entryPtrPtr;
            gType3FirstTableCount = (u16)gType3FirstTableCount + 1;
            gType3FirstTable[index] = value;
        }
        return 1;
    case 4:
        index = gType4FirstTableCount;
        if (index < 0x28) {
            value = **entryPtrPtr;
            gType4FirstTableCount = (u16)gType4FirstTableCount + 1;
            gType4FirstTable[index] = value;
        }
        return 1;
    default:
        return 0;
    }
}

