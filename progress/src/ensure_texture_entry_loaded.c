extern int gFrameCounter;
void update_texture_table_pointers(void *, int);
void load_texture_entry_into_heap(void *);
/**
 * Makes a texture-table entry ready for use unless its loaded flag (bit 1 of the u16 flags at +6) is
 * already set: entries with bit 0 set are loaded into the texture heap by
 * load_texture_entry_into_heap, others have their four reference pointers cleared via
 * update_texture_table_pointers(entry, 0). Either way the entry's load-frame stamp at +0x1C is set to
 * gFrameCounter. Called by ensure_obj_registered_in_texture_table.
 */
void ensure_texture_entry_loaded(void *entry) {
    unsigned short flags = *(unsigned short *)((char *)entry + 6);
    if (!(flags & 2)) {
        if (flags & 1) {
            load_texture_entry_into_heap(entry);
        } else {
            update_texture_table_pointers(entry, 0);
        }
        *(int *)((char *)entry + 0x1C) = gFrameCounter;
    }
}

