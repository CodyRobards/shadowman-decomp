/* identical to find_model_index_at_position (matched), with its names changed by decompdecomp */
typedef struct { char pad[0xC]; char *list; char pad2[0x12]; s16 count; } Hdr;
s32 point_inside_box(f32, f32, f32, void*);
extern Hdr *gCurrentLevel;

/**
 * Scan the current level's zone entries (stride 0x1C, count in the level header) for a type-0 entry
 * whose bounding box contains the point, and return that entry's short at +2. Returns -1 if none
 * match; the caller passes a hit to move_node_to_team_list to assign the actor node to that
 * zone/object team.
 */
s16 find_zone_object_id_at_position(f32 x, f32 y, f32 z) {
    char *entry;
    s32 objectId;
    s32 index;

    objectId = -1;
    entry = gCurrentLevel->list;
    for (index = 0; index < gCurrentLevel->count; index++) {
        if (*(s16 *)entry == 0 && point_inside_box(x, y, z, entry + 4) != 0) {
            objectId = *(s16 *)(entry + 2);
        }
        entry += 0x1C;
    }
    return objectId;
}

