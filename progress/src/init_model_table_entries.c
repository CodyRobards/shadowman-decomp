/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 func_80296878();
extern char gModelTableRomDefs[];
extern char gModelTable[];

/**
 * Startup initialisation of the model cache table: for each of the 40 entries, copies the data pointer
 * (+8) and count (+4, s16) from the ROM definition table gModelTableRomDefs (0xC-byte entries) into
 * gModelTable (0x10-byte entries), sets the entry's +0xD flag to 1 when the count is nonzero, then
 * zeroes count words at the entry's data pointer. The goto/do-while scaffolding and unused parameters
 * are kept because the original compiler needs them to reproduce the ROM code.
 */
void init_model_table_entries(s32 arg0, s32 arg1) {
  char *__repair_entry_var_a2;
    s32 clearIndex;
    char *dstEntry;
    u32 entryIndex;
    s32 entryCount;
    s32 wordOffset;
    s32 dataBase;
    char *srcEntry;

    s32 nonEmptyFlag = 1;
    /*__repair_loop_weight*/    for (;;) {
        { entryIndex = 0; }
        if (!(0)) {
            break;
        }
    }
    loop_goto_2:
    {
 srcEntry = gModelTableRomDefs;
    dstEntry = gModelTable;
    }
    if (0)
    {
        goto loop_goto_2;
    }
loop_1:
    entryCount = (*(s16 *)((char *)(srcEntry) + 4));
    (*(s32 *)((char *)(dstEntry) + 0)) = (s32) (*(s32 *)((char *)(srcEntry) + 8));
    (*(s32 *)((char *)(dstEntry) + 4)) = (s32) entryCount;
    { if (entryCount != 0) {
        (*(s8 *)((char *)(dstEntry) + 0xD)) = nonEmptyFlag;
    } else {
        (*(s8 *)((char *)(dstEntry) + 0xD)) = 0;
    } }
    do { clearIndex = 0; } while (0);
    if ((*(s16 *)((char *)(srcEntry) + 4)) > 0) {
        s32 moreToClear;

        loop_goto_1:
        {
do{
            wordOffset = clearIndex * 4;}while(0);
            do { clearIndex += 1; } while (0);
            dataBase = (*(s32 *)((char *)(srcEntry) + 8));
            moreToClear = clearIndex < *(s16 *)(srcEntry + 4);
            *(s32 *)(wordOffset + dataBase) = 0;
        }
        if (moreToClear)
        {
            goto loop_goto_1;
        }
    }
    srcEntry += 0xC;
    do { entryIndex += 1; } while (0);
    dstEntry += 0x10;
    if (entryIndex >= 0x28U) {
        return;
    }
    goto loop_1;
}

