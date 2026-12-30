typedef struct { char pad[0xC]; char *list; char pad2[0x12]; s16 count; } Hdr;
s32 point_inside_box(f32, f32, f32, void*);
extern Hdr *gCurrentLevel;

/**
 * Scans the current level's box list (gCurrentLevel->list, gCurrentLevel->count entries of 0x1C bytes:
 * s16 type at +0, s16 modelIndex at +2, box floats at +4) and returns the modelIndex of the last
 * type-0 entry whose box contains the point, or -1 if none does. The caller uses a non-negative result
 * as an index into the object-list heads for the object's position.
 */
s16 find_model_index_at_position(f32 x, f32 y, f32 z) {
    char *entry;
    s32 modelIndex;
    s32 index;

    modelIndex = -1;
    entry = gCurrentLevel->list;
    for (index = 0; index < gCurrentLevel->count; index++) {
        if (*(s16 *)entry == 0 && point_inside_box(x, y, z, entry + 4) != 0) {
            modelIndex = *(s16 *)(entry + 2);
        }
        entry += 0x1C;
    }
    return modelIndex;
}

