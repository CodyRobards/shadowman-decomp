typedef struct { u16 a; u16 b; u8 *data; } E230AA8;
void setMem(u8 *, s32, s32);
extern E230AA8 *gHeapBlockTable;
extern s32 D_80059898;
extern u32 gHeapBlockCount;

u8 *heap_allocate_blocks(u32 size, s16 id)
{
    u16 count;
    u32 i;
    u32 j;
    u8 ok;

    count = (size + 0xFF) >> 8;
    D_80059898 = 0;
    for (i = 0; i < gHeapBlockCount; i++) {
    }
    for (i = 0; i < gHeapBlockCount; i++) {
        if (gHeapBlockTable[i].a == 0xFFFF) {
            ok = 1;
            for (j = 0; j < count; j++) {
                if (gHeapBlockTable[i + j].a != 0xFFFF) {
                    ok = 0;
                }
            }
            if (ok) {
                for (j = 0; j < count; j++) {
                    gHeapBlockTable[i + j].a = id;
                    gHeapBlockTable[i + j].b = count;
                }
                setMem(gHeapBlockTable[i].data, 0, size);
                return gHeapBlockTable[i].data;
            }
        }
    }
    return 0;
}

