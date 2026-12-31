extern s16 gType3SecondTableCount;
extern s16 gType4SecondTableCount;
extern u16 gType4SecondTable[];
extern u16 gType3SecondTable[];

/**
 * Appends the u16 reached through entryPtrPtr to the second (unk44) entry table of a type-3 (case 3)
 * or type-4 (case 4) actor object, bumping that table's count, and returns 1; other types return 0.
 * Note case 4's capacity check reads the type-3 count, as in the original.
 */
s32 append_entry_to_type34_second_table(u16 **entryPtrPtr, s32 objectType) {
    switch (objectType) {
    case 3:
        if (gType3SecondTableCount < 0x28) {
            gType3SecondTable[gType3SecondTableCount] = **entryPtrPtr;
            gType3SecondTableCount++;
        }
        return 1;
    case 4:
        if (gType3SecondTableCount < 0x28) {
            gType4SecondTable[gType4SecondTableCount] = **entryPtrPtr;
            gType4SecondTableCount++;
        }
        return 1;
    default:
        return 0;
    }
}

