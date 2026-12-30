typedef struct {
    u8 pad0[0x1C];
    s32 lastUsedFrame;
} TextureTableEntry;

typedef struct {
    u8 pad0[6];
    u16 textureIndex;
    s32 modeFlag;
} TextureRef;

extern TextureTableEntry *gTextureTable;
extern s32 gFrameCounter;
extern s32 gTextureHeapFailedAllocSize;
extern u16 gTextureHeapSlotCount;
extern char D_20220C[];

void load_texture_entry_into_heap(TextureTableEntry *);
void evict_oldest_texture_entry(s32);
void compact_texture_slots_once(void);
u32 count_texture_heap_slots_scaled(s32);
s32 count_texture_heap_free_runs(void);
void sprintf(char *, char *, ...);

/**
 * Ensures an animation track's texture is resident in the texture heap.
 * If the track's mode flag is set, the texture entry is merely touched
 * (its last-used frame stamp is refreshed); otherwise it is loaded into
 * the heap. While that allocation keeps failing, the oldest texture
 * entries are evicted (mode 0 for the first 50 retries, mode 1 after)
 * and the heap compacted, retrying the load each time; after 100 retries
 * heap statistics are formatted into a debug buffer. The dead_count_*
 * counters have no effect and are kept only to preserve the match.
 */
void load_texture_entry_with_eviction_retries(TextureRef *track) {
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u8 dead_count_4 = 0;
    char debugStatsBuf[0x100];
    u32 retryCount = 0;
    TextureTableEntry *textureEntry;
    u32 statTotal;
    u32 statLocked;
    s32 modeFlag;
    u32 totalKiB;

    do {
        textureEntry = &gTextureTable[track->textureIndex];
        modeFlag = track->modeFlag;
        if (modeFlag != 0) {
            textureEntry->lastUsedFrame = gFrameCounter;
        } else {
            load_texture_entry_into_heap(textureEntry);
        }
        if (gTextureHeapFailedAllocSize == 0) {
            break;
        }
        {
            if (retryCount < 0x32) {
                evict_oldest_texture_entry(0);
            } else {
                evict_oldest_texture_entry(1);
            }
            retryCount++;
            compact_texture_slots_once();
            if (retryCount > 100) {
                statTotal = (gTextureHeapSlotCount << 8) - count_texture_heap_slots_scaled(0);
                totalKiB = statTotal >> 10;
                statLocked = count_texture_heap_slots_scaled(1) >> 10;
                statTotal = totalKiB - statLocked;
                sprintf(debugStatsBuf, D_20220C, statTotal, statLocked, count_texture_heap_free_runs());
            } else {
                dead_count_0++;
            }
        }
        dead_count_1++;
        dead_count_2++;
        dead_count_3++;
        dead_count_4++;
    } while (gTextureHeapFailedAllocSize != 0);
}
