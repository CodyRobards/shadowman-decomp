typedef struct { u16 link; u16 flags; u8 *data; } TextureHeapSlot;
typedef struct { void *owner; s16 textureId; s16 state; u8 pad[0x18]; } TextureTableEntry;
typedef struct { u8 pad00[0x2C]; s16 animId; u8 pad2E[0xA]; } CameraMotionTableEntry;
s32 mem_block_alloc_zeroed();
void clear_texture_heap_globals(void);
extern s16 gPreloadAnimListLargeRam[];
extern s16 gPreloadAnimListSmallRam[];
extern u32 gRamSize;
extern CameraMotionTableEntry gCameraMotionTable[];
extern u8 gTextureArchive[];
extern TextureTableEntry *gTextureTable;
extern TextureHeapSlot *gTextureHeapSlots;
extern u8 *gTextureHeapData;
extern u16 gTextureHeapSlotCount;

/* Boot-time texture heap setup, called during early init. Clears the old
 * globals, then sizes the heap by RAM: more than 4 MB gets 0x600 256-byte
 * slots instead of 0x300. It allocates the slot array, the data block
 * carved into one 256-byte chunk per slot, and the 0x76C-entry texture
 * table, then pre-registers every animation from the RAM-size-dependent
 * preload list (a -1-terminated list of gCameraMotionTable indices) so
 * its texture id is already in the table with state 4. The owner value
 * gTextureArchive is the tag pre-registered entries carry. */
void init_texture_heap(void) {
    u32 index;
    s16 *preloadList;
    s32 listPos;

    clear_texture_heap_globals();
    if (gRamSize > 0x400000) {
        gTextureHeapSlotCount = 0x600;
    } else {
        gTextureHeapSlotCount = 0x300;
    }
    gTextureHeapSlots = (TextureHeapSlot *)mem_block_alloc_zeroed(gTextureHeapSlotCount * 8, 3, 0);
    gTextureHeapData = (u8 *)mem_block_alloc_zeroed(gTextureHeapSlotCount << 8, 3, 0);
    gTextureTable = (TextureTableEntry *)mem_block_alloc_zeroed(0xED80, 3, 0);
    {
    u8 *slotData;
    slotData = gTextureHeapData;
    for (index = 0; index < gTextureHeapSlotCount; index++) {
        gTextureHeapSlots[index].data = slotData;
        slotData += 0x100;
        gTextureHeapSlots[index].link = 0xFFFF;
        gTextureHeapSlots[index].flags = 0;
    }
    }
    preloadList = (gRamSize > 0x400000) ? gPreloadAnimListLargeRam : gPreloadAnimListSmallRam;
    if (*preloadList != -1) {
        listPos = 0;
        do {
        s32 animId;
        s32 found;
        animId = gCameraMotionTable[preloadList[listPos++]].animId;
        found = 0;

        for (index = 0; index < 0x76C; index++) {
            if (gTextureTable[index].owner == gTextureArchive && gTextureTable[index].textureId == animId) {
                found = 1;
                break;
            }
        }
        do { do { do { if (!found) {
            for (index = 0; index < 0x76C; index++) {
                if (gTextureTable[index].owner == NULL && gTextureTable[index].textureId == 0) {
                    gTextureTable[index].owner = gTextureArchive;
                    do { do { gTextureTable[index].textureId = animId; } while (0); } while (0);
                    gTextureTable[index].state = 4;
                    break;
                }
            }
        } } while (0); } while (0); } while (0);
        } while (preloadList[listPos] != -1);
    }
}
