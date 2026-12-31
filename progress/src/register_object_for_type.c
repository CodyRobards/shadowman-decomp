extern char gSpawnTypeObjectTypeMap[];
extern char gObjectTypeTable[];

/**
 * Looks up a spawn type in the six-entry spawn-type-to-object-type map and, when found, links the
 * spawned object's word at +8 into that object-type table entry (clearing its +0xC word). Returns 1
 * when a matching spawn type was registered, otherwise 0; spawn_object_from_record calls it for
 * freshly spawned objects.
 */
u32 register_object_for_type(s32 spawnType, void *spawnedObject) {
    char *lookupEntry;
    char *objectTypeTable;
    s32 objectTypeIndex;
    s32 noIndexYet;
    u32 entriesScanned;
    u32 found;
    char *objectTypeEntry;

    found = 0;
    objectTypeIndex = -1;
    entriesScanned = found;
    noIndexYet = objectTypeIndex;
    objectTypeTable = gObjectTypeTable;
    lookupEntry = gSpawnTypeObjectTypeMap;
    for (;;) {
        if (objectTypeIndex == noIndexYet) {
            entriesScanned += 1;
            if (*(s32 *)lookupEntry == spawnType) {
                found = 1;
                objectTypeIndex = *(s32 *)(lookupEntry + 4);
                objectTypeEntry = (void *) (((objectTypeIndex * 0x14)) + (s32) objectTypeTable);
                *(s32 *)(objectTypeEntry + 8) = *(s32 *)((char *)spawnedObject + 8);
                *(s32 *)(objectTypeEntry + 0xC) = 0;
            }
            lookupEntry += 8;
            if (entriesScanned < 6U) {
                continue;
            }
        }
        break;
    }
    return found;
}

