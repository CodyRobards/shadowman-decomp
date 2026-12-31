extern s32 gPairedIdTable[];

/**
 * Scans the six {id, pairedId} pairs in gPairedIdTable for id and returns its paired value, or -1 when
 * no pair matches. The camera-motion helpers use it to map a motion angle-target object's id to the
 * current actor slot to read.
 */
s32 lookup_paired_id_value(s32 id) {
    s32 *entries;
    s32 pairedValue;
    u32 index;
    s32 notFound = -1;

    pairedValue = notFound;
    index = 0;
    do { entries = gPairedIdTable; } while (0);
    for (;;) {
        if (pairedValue == notFound) {
            index += 1;
            if (id == entries[0]) {
                pairedValue = entries[1];
            }
            entries += 2;
            if (index < 6U) {
                continue;
            }
        }
        break;
    }
    return pairedValue;
}

