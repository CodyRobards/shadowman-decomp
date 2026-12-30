typedef struct { u16 unk0; u16 unk2; u8 *data; } E74;
typedef struct { void *owner; s16 id; s16 state; u8 pad[0x18]; } E70;
typedef struct { u8 pad0[0x2C]; s16 anim; u8 pad2E[0xA]; } E4F4;
s32 memBlockAllocZeroed();
void clear_texture_heap_globals(void);
extern s16 gPreloadAnimListLargeRam[];
extern s16 gPreloadAnimListSmallRam[];
extern u32 gRamSize;
extern E4F4 gCameraMotionTable[];
extern u8 D_8004AE48[];
extern E70 *gTextureTable;
extern E74 *gTextureHeapSlots;
extern u8 *gTextureHeapData;
extern u16 gTextureHeapSlotCount;

void init_texture_heap(void) {
    u32 i;
    s16 *list;
    s32 j;

    clear_texture_heap_globals();
    if (gRamSize > 0x400000) {
        gTextureHeapSlotCount = 0x600;
    } else {
        gTextureHeapSlotCount = 0x300;
    }
    gTextureHeapSlots = (E74 *)memBlockAllocZeroed(gTextureHeapSlotCount * 8, 3, 0);
    gTextureHeapData = (u8 *)memBlockAllocZeroed(gTextureHeapSlotCount << 8, 3, 0);
    gTextureTable = (E70 *)memBlockAllocZeroed(0xED80, 3, 0);
    {
    u8 *data;
    data = gTextureHeapData;
    for (i = 0; i < gTextureHeapSlotCount; i++) {
        gTextureHeapSlots[i].data = data;
        data += 0x100;
        gTextureHeapSlots[i].unk0 = 0xFFFF;
        gTextureHeapSlots[i].unk2 = 0;
    }
    }
    list = (gRamSize > 0x400000) ? gPreloadAnimListLargeRam : gPreloadAnimListSmallRam;
    if (*list != -1) {
        j = 0;
        do {
        s32 anim;
        s32 found;
        anim = gCameraMotionTable[list[j++]].anim;
        found = 0;

        for (i = 0; i < 0x76C; i++) {
            if (gTextureTable[i].owner == D_8004AE48 && gTextureTable[i].id == anim) {
                found = 1;
                break;
            }
        }
        do { do { do { if (!found) {
            for (i = 0; i < 0x76C; i++) {
                if (gTextureTable[i].owner == NULL && gTextureTable[i].id == 0) {
                    gTextureTable[i].owner = D_8004AE48;
                    do { do { gTextureTable[i].id = anim; } while (0); } while (0);
                    gTextureTable[i].state = 4;
                    break;
                }
            }
        } } while (0); } while (0); } while (0);
        } while (list[j] != -1);
    }
}
