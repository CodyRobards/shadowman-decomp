s32 evict_oldest_model_entry();
void func_80230D28(void *arg0, s32 *arg1);
void load_model_from_archive();
extern char gModelArchive[];
extern s32 gFrameCounter;
extern char gModelCacheEntries[];

typedef struct {
    u16 flags;
    s32 time;
    s32 *data;
    char pad[0x1C];
} Entry802308A4;

void ensure_model_loaded(s16 index, s32 *arg1)
{
    Entry802308A4 *base = (Entry802308A4 *) gModelCacheEntries;
    Entry802308A4 *entry = &base[index];

    if (entry->flags & 1) {
        func_80230D28(entry, arg1);
        *arg1 = *entry->data;
        entry->time = gFrameCounter;
        return;
    }
    for (;;) {
        func_80230D28(entry, arg1);
        load_model_from_archive(gModelArchive, index, -1, arg1, 0, ((index + 0x1F4) << 8) | 3);
        if (*arg1 != 0) {
            entry->flags |= 3;
            entry->time = gFrameCounter;
            return;
        }
        if (!(evict_oldest_model_entry() & 0xFF) || (entry->flags & 1)) {
            return;
        }
    }
}

