/* One object-type record (0x14 bytes in gObjectTypeTable): a nonzero word
 * at +0x08 marks the entry usable, and its id letter is at +0x10. */
typedef struct {
    s32 unk00;
    s32 unk04;
    s32 field08;
    s32 unk0C;
    u8 id;
    u8 pad[3];
} ObjectTypeEntry;
extern ObjectTypeEntry gObjectTypeTable[20];

/**
 * Find an object type by its id letter: scan the first 20 entries of
 * gObjectTypeTable and return the index of the first entry whose id
 * matches and whose +0x08 word is nonzero, or -1 if there is none.
 * parse_text_entries uses the index to link a text entry to its type
 * record. The loop's late-break shape is kept as matched.
 */
s32 find_object_type_by_id(u8 id) {
    s32 i;
    s32 index = -1;
    for (i = 0; i < 20; i++) {
        if (index == -1) {
            if (gObjectTypeTable[i].id == id && gObjectTypeTable[i].field08 != 0) {
                index = i;
            }
        } else {
            break;
        }
    }
    return index;
}
