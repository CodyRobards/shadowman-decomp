typedef struct Obj {
    s32 id;
    s16 sub;
    s16 pad;
    s32 data;
} Obj;

typedef struct Slot {
    s32 id;
    s16 sub;
    s16 pad;
    Obj *refs[4];
    u16 index;
    u8 pad2[6];
} Slot;

extern Slot *gTextureTable;
void update_texture_table_pointers(Slot *arg0, s32 arg1);

/**
 * Find or register an object in the 1900-entry texture table keyed by (id, sub): reuses a matching
 * entry with a free reference slot, appends the object to an existing matching entry (propagating the
 * first object's data to the others), or claims a blank entry. Returns the entry, or NULL if the table
 * is full.
 */
Slot *find_or_add_texture_entry(Obj *obj) {
    u32 slotIndex;
    u32 refIndex;

    for (slotIndex = 0; slotIndex < 0x76C; slotIndex++) {
        if (obj->id == gTextureTable[slotIndex].id && obj->sub == gTextureTable[slotIndex].sub && gTextureTable[slotIndex].refs[0] == 0) {
            gTextureTable[slotIndex].refs[0] = obj;
            gTextureTable[slotIndex].index = slotIndex;
            return &gTextureTable[slotIndex];
        }
    }
    for (slotIndex = 0; slotIndex < 0x76C; slotIndex++) {
        if (obj->id == gTextureTable[slotIndex].id && obj->sub == gTextureTable[slotIndex].sub) {
            for (refIndex = 0; refIndex < 4; refIndex++) {
                if (gTextureTable[slotIndex].refs[refIndex] == obj) {
                    return &gTextureTable[slotIndex];
                }
            }
            for (refIndex = 0; gTextureTable[slotIndex].refs[refIndex] != 0 && refIndex < 4; refIndex++) {
            }
            gTextureTable[slotIndex].refs[refIndex] = obj;
            if (gTextureTable[slotIndex].refs[0]->data != 0) {
                update_texture_table_pointers(&gTextureTable[slotIndex], gTextureTable[slotIndex].refs[0]->data);
            }
            return &gTextureTable[slotIndex];
        }
    }
    for (slotIndex = 0; slotIndex < 0x76C; slotIndex++) {
        if (gTextureTable[slotIndex].id == 0 && gTextureTable[slotIndex].sub == 0) {
            gTextureTable[slotIndex].id = obj->id;
            gTextureTable[slotIndex].sub = obj->sub;
            gTextureTable[slotIndex].refs[0] = obj;
            gTextureTable[slotIndex].index = slotIndex;
            return &gTextureTable[slotIndex];
        }
    }
    return 0;
}

