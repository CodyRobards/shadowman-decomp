extern u32 gRamSize;
extern void *gHeapBlockTable;
extern void *D_80059894;
extern u32 gHeapBlockCount;
extern u32 gModelCacheEntries;
void *memBlockAllocZeroed(s32, s32, s32);
void setMem(void *, s32, s32);
void func_8023067C(void);

void func_802305A0(void) {
    u32 i;
    u8 *buf;
    u16 *row;

    func_8023067C();
    setMem(&gModelCacheEntries, 0, 0x4E20);
    if (gRamSize > 0x400000) {
        gHeapBlockCount = 0x400;
    } else {
        gHeapBlockCount = 0x200;
    }
    gHeapBlockTable = memBlockAllocZeroed(gHeapBlockCount * 8, 3, 0);
    buf = memBlockAllocZeroed(gHeapBlockCount << 8, 3, 0);
    i = 0;
    D_80059894 = buf;
    if (gHeapBlockCount != 0) {
        u16 marker = 0xFFFF;
        u32 count = gHeapBlockCount;
        row = gHeapBlockTable;
        __repair_rows: {
            do { { row[0] = marker;
            ((u8 **)row)[1] = buf;
            buf += 0x100;
            row[1] = 0; }
} while (0);
            row += 4;/*__repair_loop_weight*/do {do {do {
            i++;} while (0);} while (0);} while (0);
        }
if (i < count) goto __repair_rows;
    }
}
