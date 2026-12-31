extern int gFrameCounter;
void update_texture_table_pointers(void *, int);
void load_texture_entry_into_heap(void *);
void ensure_texture_entry_loaded(void *arg0) {
    unsigned short f = *(unsigned short *)((char *)arg0 + 6);
    if (!(f & 2)) {
        if (f & 1) {
            load_texture_entry_into_heap(arg0);
        } else {
            update_texture_table_pointers(arg0, 0);
        }
        *(int *)((char *)arg0 + 0x1C) = gFrameCounter;
    }
}

