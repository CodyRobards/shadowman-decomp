/**
 * compact_texture_slots_once - move one texture-heap block into free space.
 *
 * The heap is an array of 8-byte slots (gTextureHeapSlots): id 0xFFFF marks
 * a free slot, bit 0x8000 in id marks a locked (immovable) block, len counts
 * 256-byte units and data points at the block's bytes. This finds the first
 * free slot, then looks for a movable block whose ids match whatever the
 * free run contains; on a fit it copies the block's data with the raw
 * memcpy at 0x80103480, moves the slot ids/lengths, rebases the block's
 * internal pointers to the new address and updates the texture-table
 * entries for its id. One block is moved per call; the allocator
 * (alloc_zeroed_memory) calls it between retries.
 */
typedef struct {
    u16 id;
    u16 len;
    void *data;
} TextureHeapSlot;
typedef struct {
    u8 pad[0x20];
} TextureTableEntry;

extern TextureTableEntry *gTextureTable;
extern TextureHeapSlot *gTextureHeapSlots;
extern u16 gTextureHeapSlotCount;

#define SLOT_FREE_ID    0xFFFF
#define SLOT_LOCKED_BIT 0x8000
#define SLOT_UNIT_BYTES 256

void copy_memory_bytes(void *, void *, s32);
void rebase_texture_pointers(void *, void *);
void update_texture_table_pointers(void *, void *);

void compact_texture_slots_once(void) {
    u32 scan;
    u32 freePos;
    u32 k;
    u32 blockLen;
    s32 fits;

    if (gTextureHeapSlots == 0) {
        return;
    }
    freePos = -1;
    for (scan = 0; scan < gTextureHeapSlotCount; scan += gTextureHeapSlots[scan].len) {
        if (gTextureHeapSlots[scan].id == SLOT_FREE_ID) {
            freePos = scan;
            break;
        }
    }
    while (scan < gTextureHeapSlotCount) {
        if (gTextureHeapSlots[scan].id != SLOT_FREE_ID && !(gTextureHeapSlots[scan].id & SLOT_LOCKED_BIT) && freePos != -1) {
            blockLen = gTextureHeapSlots[scan].len;
            fits = 1;
            for (k = 0; k < blockLen; k++) {
                if (gTextureHeapSlots[freePos + k].id != SLOT_FREE_ID && gTextureHeapSlots[freePos + k].id != gTextureHeapSlots[scan + k].id) {
                    fits = 0;
                }
            }
            if (!fits) {
                scan += gTextureHeapSlots[scan].len;
                continue;
            } else {
                copy_memory_bytes(gTextureHeapSlots[freePos].data, gTextureHeapSlots[scan].data, blockLen << 8);
                for (k = 0; k < blockLen; k++) {
                    gTextureHeapSlots[freePos + k].id = gTextureHeapSlots[scan + k].id;
                    gTextureHeapSlots[freePos + k].len = gTextureHeapSlots[scan + k].len;
                    gTextureHeapSlots[scan + k].id = SLOT_FREE_ID;
                    gTextureHeapSlots[scan + k].len = 0;
                }
                rebase_texture_pointers(gTextureHeapSlots[scan].data, gTextureHeapSlots[freePos].data);
                update_texture_table_pointers(&gTextureTable[gTextureHeapSlots[freePos].id], gTextureHeapSlots[freePos].data);
                return;
            }
        }
        if (gTextureHeapSlots[scan].id == SLOT_FREE_ID) {
            scan++;
        } else {
            scan += gTextureHeapSlots[scan].len;
        }
    }
}
