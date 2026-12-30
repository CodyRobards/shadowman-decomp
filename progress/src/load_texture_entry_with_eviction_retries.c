typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} E8022F9D8;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    s32 unk8;
} A8022F9D8;

extern E8022F9D8 *gTextureTable;
extern s32 gFrameCounter;
extern s32 gTextureHeapFailedAllocSize;
extern u16 gTextureHeapSlotCount;
extern char D_20220C[];

void load_texture_entry_into_heap(E8022F9D8 *);
void evict_oldest_texture_entry(s32);
void compact_texture_slots_once(void);
u32 count_texture_heap_slots_scaled(s32);
s32 count_texture_heap_free_runs(void);
void sprintf(char *, char *, ...);

void load_texture_entry_with_eviction_retries(A8022F9D8 *arg0) {
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u8 dead_count_4 = 0;
    char buf[0x100];
    u32 count = 0;
    E8022F9D8 *e;
    u32 a;
    u32 b;
    s32 temp;
    u32 temp2;

    do {
        e = &gTextureTable[arg0->unk6];
        temp = arg0->unk8;
        if (temp != 0) {
            e->unk1C = gFrameCounter;
        } else {
            load_texture_entry_into_heap(e);
        }
        if (gTextureHeapFailedAllocSize == 0) {
            break;
        }
        {
            if (count < 0x32) {
                evict_oldest_texture_entry(0);
            } else {
                evict_oldest_texture_entry(1);
            }
            count++;
            compact_texture_slots_once();
            if (count > 100) {
                a = (gTextureHeapSlotCount << 8) - count_texture_heap_slots_scaled(0);
                temp2 = a >> 10;
                b = count_texture_heap_slots_scaled(1) >> 10;
                a = temp2 - b;
                sprintf(buf, D_20220C, a, b, count_texture_heap_free_runs());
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

