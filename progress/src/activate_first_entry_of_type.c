typedef struct { s16 type; u8 pad; u8 flags; u8 unknown[28]; } Entry;
extern Entry D_80030630[30];
extern u8 gRemainingInstanceCounts[];
/**
 * Activate the first inactive entry of the given type in the 30-entry
 * table at D_80030630: type 25 aliases to 7, types 23/20/1 increment
 * their remaining-instance counters (the counterpart of
 * decrement_actor_instance_count), and the matched entry gets flag
 * bit 3 set if none of bits 0x38 are set. Types 26 and 30 instead
 * fall back to entries 19 and 23 when the matched entry is already
 * active. Returns 1 if a matching entry was found, else 0.
 */
s32 activate_first_entry_of_type(u32 entryType)
{
    Entry *entryTable;
    Entry *entry;
    Entry *end;
    u32 fallbackTypeA, fallbackTypeB;
    if (entryType == 25) entryType = 7;
    switch (entryType) {
    case 23: gRemainingInstanceCounts[1]++; break;
    case 20: gRemainingInstanceCounts[0]++; break;
    case 1: gRemainingInstanceCounts[2]++; break;
    }
    fallbackTypeA = 26;
    entryTable = D_80030630;
    fallbackTypeB = 30;
    entry = entryTable;
    end = entry + 30;
    do {
        if (entry->type == (s32)entryType) {
            if (entryType == fallbackTypeA && (entry->flags & 0x38)) entry = entryTable + 19;
            if (entryType == fallbackTypeB) {
                if (!(entry->flags & 0x38)) goto activate;
                entry = entryTable + 23;
            }
            if (!(entry->flags & 0x38)) {
activate:
                entry->flags |= 8;
            }
            return 1;
        }
        entry++;
    } while ((s32)entry < (s32)end);
    return 0;
}
